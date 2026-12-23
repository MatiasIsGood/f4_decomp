// src/f4staging/f4blk_142830000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142834550
namespace f4m_142834550 {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x140];
	unsigned __int64 u148;
	char pad150[0x70];
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
	unsigned __int64 u1d0;
	unsigned __int64 u1d8;
};

extern char DAT_142c677cc[];
extern void* DAT_1430970e8[];
void FUN_141cd4740(Object*, unsigned __int64, unsigned char);
void FUN_141b97820(Object*, const BSFixedString&);

Object* FUN_142834550(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141cd4740(apThis, auiArg1, 1);
	apThis->pVtable = DAT_1430970e8;
	apThis->u1c0 = 0;
	apThis->u1c8 = 0;
	apThis->u1d0 = 0;
	apThis->u1d8 = 0;
	apThis->u148 = 0;
	FUN_141b97820(apThis, BSFixedString((const char*)DAT_142c677cc));
	return apThis;
}
}   // namespace f4m_142834550

// @f4 0x142834610
namespace f4m_142834610 {
class NiRTTI;
class NiNode;
extern NiRTTI DAT_146721908;

extern unsigned int FUN_141b10470(unsigned int &aiCRC, char const *__restrict apString, int eForceCase, unsigned int aInitialValue);
extern void FUN_141b10740(unsigned int &aiCRC, void const *__restrict apData, unsigned int aiByteCount, unsigned int aInitialValue);
extern void *FUN_140042a00(unsigned __int64 blocksize);

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

class TextureSet : public NiRefObject {
public:
  virtual void t2();
  virtual void t3();
  virtual void t4();
  virtual void t5();
  virtual void t6();
  virtual void t7();
  virtual void t8();
  virtual void t9();
  virtual void t10();
  virtual void t11();
  virtual void t12();
  virtual void t13();
  virtual void t14();
  virtual void t15();
  virtual void t16();
  virtual void t17();
  virtual void t18();
  virtual void t19();
  virtual void t20();
  virtual void t21();
  virtual void t22();
  virtual void t23();
  virtual void t24();
  virtual void t25();
  virtual void t26();
  virtual void t27();
  virtual void t28();
  virtual void t29();
  virtual void t30();
  virtual void t31();
  virtual void t32();
  virtual void t33();
  virtual void t34();
  virtual void t35();
  virtual void t36();
  virtual void t37();
  virtual void t38();
  virtual void t39();
  virtual void t40();
  virtual const char *GetTexturePath(unsigned index);
};

class MaterialBase {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual int GetType();
  char pad8[0x70];
  TextureSet *textureSet;
};

__declspec(align(16)) class NiAVObject : public NiRefObject {
public:
  static void *operator new(size_t size) { return FUN_140042a00(size); }
  virtual const NiRTTI *GetRTTI() const;
  char pad10[0x18];
  NiNode *parent;
  unsigned __int64 flags;
};

class NiNode : public NiAVObject {
public:
  virtual void n3();
  virtual void n4();
  virtual void n5();
  virtual void n6();
  virtual void n7();
  virtual void n8();
  virtual void n9();
  virtual void n10();
  virtual void n11();
  virtual void n12();
  virtual void n13();
  virtual void n14();
  virtual void n15();
  virtual void n16();
  virtual void n17();
  virtual void n18();
  virtual void n19();
  virtual void n20();
  virtual void n21();
  virtual void n22();
  virtual void n23();
  virtual void n24();
  virtual void n25();
  virtual void n26();
  virtual void n27();
  virtual void n28();
  virtual void n29();
  virtual void n30();
  virtual void n31();
  virtual void n32();
  virtual void n33();
  virtual void n34();
  virtual void n35();
  virtual void n36();
  virtual void n37();
  virtual void n38();
  virtual void n39();
  virtual void n40();
  virtual void n41();
  virtual void n42();
  virtual void n43();
  virtual void n44();
  virtual void n45();
  virtual void n46();
  virtual void n47();
  virtual void n48();
  virtual void n49();
  virtual void n50();
  virtual void n51();
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool firstAvail);
};

struct ShaderProperty : NiAVObject {
  char pad38[0x20];
  MaterialBase *material;
};

struct EffectState {
  char pad0[0x28];
  unsigned char flags;
};

class BSGeometry : public NiAVObject {
public:
  char pad38[0xf8];
  EffectState *effect;
  ShaderProperty *shaderProperty;
  void *skin;
  unsigned __int64 id;
};

struct UIPropCRC {
  int type;
  unsigned crc[6];
  bool b0, b1;
};

namespace NVFlex {
class DebrisData {
public:
  char data[0x90];
};

class BSNiNode : public NiNode {
  char padBSNi[0x140 - sizeof(NiNode)];
};

class DebrisInstanceNode : public BSNiNode {
public:
  static NiPointer<DebrisInstanceNode> Interpose(BSGeometry *geom);
  unsigned __int64 m_key;
  NiPointer<BSGeometry> m_geom;
  DebrisData m_data;
  bool m_initialUpdate;
private:
  DebrisInstanceNode(unsigned __int64 key, BSGeometry *geom);
};

// src: PC_PDB_2019 0x142834610
NiPointer<DebrisInstanceNode> DebrisInstanceNode::Interpose(BSGeometry *geom) {
  if (!geom)
    return NiPointer<DebrisInstanceNode>();
  if (geom->skin)
    return NiPointer<DebrisInstanceNode>();
  ShaderProperty *prop = geom->shaderProperty;
  if (!prop || prop->GetRTTI() != &DAT_146721908 || (prop->flags & 0x2000000000000000) > 0)
    return NiPointer<DebrisInstanceNode>();
  if (geom->effect && (geom->effect->flags & 1))
    return NiPointer<DebrisInstanceNode>();
  MaterialBase *material = prop->material;
  TextureSet *textures = material->textureSet;
  NiPointer<TextureSet> keep(textures);
  UIPropCRC uipropCRC;
  uipropCRC.type = material->GetType();
  if (textures) {
    FUN_141b10470(uipropCRC.crc[0], textures->GetTexturePath(0), 2, 0);
    FUN_141b10470(uipropCRC.crc[1], textures->GetTexturePath(1), 2, 0);
    FUN_141b10470(uipropCRC.crc[2], textures->GetTexturePath(2), 2, 0);
    FUN_141b10470(uipropCRC.crc[3], textures->GetTexturePath(7), 2, 0);
    FUN_141b10470(uipropCRC.crc[4], textures->GetTexturePath(4), 2, 0);
    FUN_141b10470(uipropCRC.crc[5], textures->GetTexturePath(2), 2, 0);
  } else {
    for (int i = 0; i < 6; i++)
      uipropCRC.crc[i] = 0;
  }
  uipropCRC.b0 = (prop->flags & 0x4000000) > 0;
  uipropCRC.b1 = (prop->flags & 0x1000) > 0;
  unsigned db = 0;
  FUN_141b10740(db, &uipropCRC, 0x20, 0);
  unsigned __int64 key = ((unsigned __int64)db << 32) | geom->id;
  DebrisInstanceNode *node = new DebrisInstanceNode(key, geom);
  if (geom->parent)
    geom->parent->AttachChild(node, true);
  node->AttachChild(geom, true);
  return NiPointer<DebrisInstanceNode>(node);
}
} // namespace NVFlex
}   // namespace f4m_142834610
