// src/f4staging/f4blk_1404c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1404c3470
namespace f4m_1404c3470 {
// Builds the 3D of a texture set: a new fade node named after the form's editor ID.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* string);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pointer)
    {
        T* previous = object;
        if (previous != pointer) {
            if (pointer) {
                pointer->IncRefCount();
            }
            object = pointer;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return object; }

    T* object;
};

// A scene graph node.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};

// src: PC_PDB_2019 (class name)
class BSFadeNode : public NiAVObject {
public:
    // src: PC_PDB_2019 0x1427d04c0
    BSFadeNode();

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
};

// Gives a scene graph object its name.  src: reasoned description
void FUN_141b97820(NiAVObject* object, const BSFixedString& name);

class TESObjectREFR;

// A form record.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;   // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BGSTextureSet : public TESForm {
public:
    // src: PC_PDB_2019 0x1404c3470
    virtual void Clone3D(TESObjectREFR* reference, NiPointer<NiAVObject>& object, bool arg3);
};

// src: PC_PDB_2019 0x1404c3470
void BGSTextureSet::Clone3D(TESObjectREFR* reference, NiPointer<NiAVObject>& object, bool arg3)
{
    ScopedMemoryContext context(0x5C);
    object = new (MemoryManager::Instance().Allocate(sizeof(BSFadeNode), 0x10, true)) BSFadeNode;
    NiAVObject* node = object;
    FUN_141b97820(node, BSFixedString(GetFormEditorID()));
}
}   // namespace f4m_1404c3470

// @f4 0x1404c3620
namespace f4m_1404c3620 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1404c3620
{
    explicit ScopedMemoryContext_1404c3620(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1404c3620() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: RTTI
class BSFixedString
{
public:
    BSFixedString& operator=(const char* s);

    const char* data;
};

struct Slot_1404c3620
{
    BSFixedString name;
    char pad[8];
};

struct Owner_1404c3620
{
    char pad[0x88];
    Slot_1404c3620 slots[8];    // 0x88

    void FUN_1404c3620(int index, const char* name);
};

void Owner_1404c3620::FUN_1404c3620(int index, const char* name)
{
    ScopedMemoryContext_1404c3620 outer(0x62);
    if (index < 8)
    {
        ScopedMemoryContext_1404c3620 inner(0x62);
        slots[index].name = name;
    }
}
}   // namespace f4m_1404c3620

// @f4 0x1404c36b0
namespace f4m_1404c36b0 {
// Builds a renderer texture set from the texture paths of a texture set form.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Current memory context of this thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread memory context for the lifetime of the scope.
struct MemoryContextScope_1404c36b0 {
    explicit MemoryContextScope_1404c36b0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope_1404c36b0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (class name)
class BSShaderProperty {
public:
    // src: PC_PDB_2019 (enum name)
    enum TextureTypeEnum {
        kTotal = 10  // src: reasoned name
    };
};

// src: PC_PDB_2019 (class name)
class NiMemObject {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};

// src: PC_PDB_2019 (class name)
class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();

    uint32_t refCount;  // src: modding community
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();

protected:
    // src: PC_PDB_2019 0x141b94ee0
    NiObject();
};

// src: PC_PDB_2019 (class name)
class BSTextureSet : public NiObject {
public:
    virtual void Unk28();
    // src: modding community
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum type);
    virtual void Unk2A();
    virtual void Unk2B();
    // src: modding community
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum type, const char* filename);
};

// src: PC_PDB_2019 (class name)
class BSShaderTextureSet : public BSTextureSet {
public:
    // src: PC_PDB_2019 0x1404c43e0
    BSShaderTextureSet() {}

    BSFixedString textures[BSShaderProperty::kTotal];  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// src: PC_PDB_2019 (class name)
class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
    BSShaderTextureSet* CreateShaderTextureSet();
};

// src: PC_PDB_2019 0x1404c36b0
BSShaderTextureSet* BGSTextureSet::CreateShaderTextureSet()
{
    MemoryContextScope_1404c36b0 context(0x62);
    BSShaderTextureSet* textureSet = new BSShaderTextureSet();
    for (int i = 0; i < BSShaderProperty::kTotal; ++i) {
        BSShaderProperty::TextureTypeEnum type = static_cast<BSShaderProperty::TextureTypeEnum>(i);
        const char* filename = GetTextureFilename(type);
        if (filename && filename[0]) {
            char path[260];
            strcpy_s(path, sizeof(path), "Data\\Textures\\");
            strcat_s(path, sizeof(path), filename);
            textureSet->SetTextureFilename(type, path);
        }
    }
    return textureSet;
}
}   // namespace f4m_1404c36b0

// @f4 0x1404c39e0
namespace f4m_1404c39e0 {
// src: PC_PDB_2019 0x1404c39e0
// virtual void BGSTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const

class NiTexture
{
public:
    virtual ~NiTexture();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    T* m_pObject;
};

extern NiPointer<NiTexture> DAT_146541ff8; // default texture
extern NiPointer<NiTexture> DAT_146542000; // default sRGB texture
extern __declspec(thread) bool DAT_146a8d540;

class BSShaderManager
{
public:
    static void FUN_1427d61f0(const char* apFileName, bool abLoadNow, NiPointer<NiTexture>& aspTexture, bool abCube,
                              bool abSRGB, bool abBackground); // GetTexture
};

class BGSTextureSet
{
public:
    const char* GetTexturePath(int aiType) const
    {
        typedef const char* (*Query)(const BGSTextureSet*, int);
        return (*reinterpret_cast<Query* const*>(this))[0x148 / sizeof(Query)](this, aiType);
    }

    void GetTexture(int aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;
};

void BGSTextureSet::GetTexture(int aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    aspTexture = abSRGB ? DAT_146542000 : DAT_146541ff8;
    const char* texturePath = GetTexturePath(aiType);
    if (texturePath && *texturePath)
    {
        char fullPath[260];
        strcpy_s(fullPath, 260, "Data\\Textures\\");
        strcat_s(fullPath, 260, texturePath);
        NiPointer<NiTexture> spTexture;
        BSShaderManager::FUN_1427d61f0(fullPath, true, spTexture, false, abSRGB, DAT_146a8d540);
        aspTexture = spTexture;
    }
}
}   // namespace f4m_1404c39e0

// @f4 0x1404c3d90
namespace f4m_1404c3d90 {
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[7];
  unsigned char priority;
  char queueLinks[0x20];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  explicit BSTSmartPointer(T *value = 0) : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
  void Set(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT };
class MemoryManager;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);
extern void FUN_141ca7d50(QueuedFile *self);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c6d4;
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
  char handles[0xd0 - sizeof(QueuedFile)];

public:
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                         0, false);
  }
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile *parent)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      FUN_141ca7d50(spCollection.ptr);
  }
  T *operator->() {
    if (!spCollection.ptr)
      spCollection.Set(new T(ePriority, pParent));
    return spCollection.ptr;
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace BSResource { struct ID { unsigned uiFile, uiExt, uiDir; }; }
struct TESTexture { void *vtable; BSFixedString filename; };
extern const char *FUN_141b41fe0(const BSFixedString *);
extern BSTSmartPointer<BSTextureDB::QueuedHandles> const &FUN_1400eb450(void *);
extern void FUN_141c97b30(void *, const BSResource::ID &, bool, bool, unsigned, bool, bool, bool);
extern void FUN_141c97ef0(void *, const char *, bool, bool, unsigned, bool, bool, bool);
class BGSTextureSet {
    char formAndTextureSet[0x78];
    BSFixedString cMaterialName;
    TESTexture TexturesA[8];
    void *pDecalData;
    unsigned short iFlags;
    BSResource::ID TextureFileIDA[8];
public:
    void QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abNoSpecular) const;
};

// src: PC_PDB_2019 0x1404c3d90
void BGSTextureSet::QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abNoSpecular) const {
    MemoryContext context(0x5c);
    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(aePriority, apParent);
    for (unsigned i = 0; i < 8; ++i) {
        bool srgb = i == 0 || i == 2 || i == 4;
        if (TextureFileIDA[i].uiFile) {
            unsigned level = DAT_146a8c6d4;
            FUN_141c97b30(queuedTextures.operator->(), TextureFileIDA[i], false, i == 4, level, false, srgb, true);
        } else {
            const char *pfilename = FUN_141b41fe0(&TexturesA[i].filename);
            if (pfilename && *pfilename) {
                char path[260];
                strcpy_s(path, sizeof(path), "Data\\Textures\\");
                strcat_s(path, sizeof(path), pfilename);
                unsigned level = DAT_146a8c6d4;
                FUN_141c97ef0(FUN_1400eb450(&queuedTextures).ptr, path, true, i == 4, level, false, srgb, true);
            }
        }
    }
}
}   // namespace f4m_1404c3d90
