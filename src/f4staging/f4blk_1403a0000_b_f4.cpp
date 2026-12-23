// src/f4staging/f4blk_1403a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x1403ab150
namespace f4m_1403ab150 {
class TESForm {
public:
  virtual void InitItemImpl();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
};
class TESFile;
class TESGrass : public TESForm {};
class BGSMaterialType : public TESForm {};
struct ShaderTextureSet {
  struct Methods {
    void *slots[41];
    void (*GetTexture)(ShaderTextureSet *, unsigned);
  } *methods;
};
class BGSTextureSet : public TESForm {
public:
  char boundObjectAndTextures[0x68 - sizeof(TESForm)];
  ShaderTextureSet textures;
  char textureData[0x108 - 0x70];
  unsigned short flags;
};
class TESLandTexture : public TESForm {
  BGSTextureSet *pTextureSet;
  unsigned char surfaceData[8];
  BGSMaterialType *pMaterialType;
  unsigned char cSpecularExponent;
  int iShaderTextureIndex;
  BSSimpleList<TESGrass *> TextureGrassList;

public:
  virtual void InitItemImpl();
};
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern TESFile *FUN_140153690(const TESForm *, int);
extern void FUN_1401549f0(unsigned &, TESFile *);
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_140153d70(TESForm *, bool);
typedef BSSimpleList<TESGrass *> GrassList;
extern void FUN_1403abf80(GrassList *, void *, void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
static MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 98; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x1403ab150
void TESLandTexture::InitItemImpl() {
  MemoryContext context;
  if (initialized())
    return;
  unsigned uitempint;
  GrassList *node = &TextureGrassList, *previous = 0;
  while (node && (node->m_pkNext || node->m_item)) {
    uitempint =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(node->m_item));
    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
    TESForm *grass = FUN_140152c90(uitempint);
    if (grass && grass->formType == 0x27) {
      node->m_item = static_cast<TESGrass *>(grass);
      previous = node;
      node = node->m_pkNext;
    } else if (previous) {
      GrassList *head = previous;
      TESGrass *value =
          reinterpret_cast<TESGrass *>(static_cast<uintptr_t>(uitempint));
      if (value && (head->m_pkNext || head->m_item)) {
        GrassList *node = head;
        GrassList *previous = node;
        for (; node; node = node->m_pkNext) {
          if (node->m_item == value) {
            if (node == head) {
              GrassList *next = head->m_pkNext;
              if (next) {
                head->m_pkNext = next->m_pkNext;
                head->m_item = next->m_item;
                next->m_pkNext = 0;
                FUN_1403abf80(next, 0, 0);
                FUN_141b0f2e0(GetMemoryManager(), next, false);
              } else
                head->m_item = 0;
            } else {
              previous->m_pkNext = node->m_pkNext;
              node->m_pkNext = 0;
              FUN_1403abf80(node, 0, 0);
              FUN_141b0f2e0(GetMemoryManager(), node, false);
            }
            break;
          }
          previous = node;
        }
      }
      node = previous->m_pkNext;
    } else {
      GrassList *next = node->m_pkNext;
      if (next) {
        node->m_pkNext = next->m_pkNext;
        node->m_item = next->m_item;
        next->m_pkNext = 0;
        FUN_1403abf80(next, 0, 0);
        FUN_141b0f2e0(GetMemoryManager(), next, false);
      } else
        node->m_item = 0;
    }
  }
  if (pTextureSet) {
    uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pTextureSet));
    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
    TESForm *form = FUN_140152c90(uitempint);
    if (form && form->formType == 9)
      pTextureSet = static_cast<BGSTextureSet *>(form);
    else
      pTextureSet = 0;
    if (pTextureSet) {
      pTextureSet->textures.methods->GetTexture(&pTextureSet->textures, 0);
      pTextureSet->textures.methods->GetTexture(&pTextureSet->textures, 1);
      pTextureSet->flags |= 1;
    }
  }
  if (pMaterialType) {
    uitempint =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(pMaterialType));
    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
    TESForm *form = FUN_140152c90(uitempint);
    if (form && form->formType == 0x66)
      pMaterialType = static_cast<BGSMaterialType *>(form);
    else
      pMaterialType = 0;
  }
  FUN_140153d70(this, true);
}
}   // namespace f4m_1403ab150

// @f4 0x1403ab8e0
namespace f4m_1403ab8e0 {
// The constructor of ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 23 (0x17); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLandTexture;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403ab8e0 {
public:
    IFormFactory_1403ab8e0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403ab8e0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1403ab8e0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403ab8e0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403ab8e0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1403ab8e0

// @f4 0x1403ab9f0
namespace f4m_1403ab9f0 {
// The destructor of ConcreteFormFactory<TESLandTexture, 23>: clears the factory slot of form type 23 (0x17), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1403ab9f0 {
public:
    virtual ~FormFactoryBase_1403ab9f0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLandTexture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1403ab9f0 {
public:
    void FUN_1403ab9f0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1403ab9f0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLandTexture, 23>::FUN_1403ab9f0();
}   // namespace f4m_1403ab9f0
