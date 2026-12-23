// src/f4staging/f4blk_140130000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14013b930
namespace f4m_14013b930 {
struct NiType {
  const char *name;
  const NiType *base;
};
extern const NiType DAT_146098ca8;
extern const char *DAT_1458d4e90;
struct SceneObject;
struct SceneNode;
struct ObjectMethods {
  void *lifetime[2];
  const NiType *(*type)(SceneObject *);
  void *asObject;
  SceneNode *(*asNode)(SceneObject *);
};
struct Point3 {
  float x, y, z;
};
struct Rotation {
  float row[3][4];
  void assign(const Rotation &other) {
    for (unsigned i = 0; i < 3; ++i)
      for (unsigned j = 0; j < 4; ++j)
        row[i][j] = other.row[i][j];
  }
};
struct SceneObject {
  ObjectMethods *methods;
  unsigned __int64 references;
  const char *name;
  char localTransform[0x58];
  Rotation worldRotation;
  Point3 worldPosition;
  bool FUN_141cc00e0(unsigned char stage);
};
struct SceneNode : SceneObject {
  char sceneState[0x78];
  SceneObject **children;
  unsigned short capacity, count;
  SceneObject *child(unsigned i) { return children[i]; }
};
struct WorldReference;
struct ReferenceMethods {
  void *baseMethods[182];
  void *(*getWorldSpace)(WorldReference *);
};
struct WorldReference {
  ReferenceMethods *methods;
  char formState[0xb0];
  void *cell;
};
struct ExplosionPlacement {
  void *explosion;
  void *cell;
  WorldReference *source, *owner;
  void *world, *cause, *target, *effect;
  Point3 position;
  float positionAlignment;
  Rotation rotation;
  float scale;
  ExplosionPlacement(void *form, WorldReference *reference)
      : explosion(form), cell(0), source(0), owner(0), world(0), cause(0),
        target(0), effect(0), scale(1.0f) {}
};
extern void FUN_140fab970(ExplosionPlacement *);
unsigned FUN_14013b930(void *visitor, SceneObject *object, void *form,
                       unsigned stage, WorldReference *reference) {
  if (!object)
    return 0;
  unsigned total = 0;
  const NiType *type = object->methods->type(object);
  bool matched = false;
  for (; type; type = type->base)
    if (type == &DAT_146098ca8) {
      matched = true;
      break;
    }
  if (matched && object->FUN_141cc00e0(static_cast<unsigned char>(stage))) {
    ExplosionPlacement placement(form, reference);
    placement.source = reference;
    placement.world = reference->methods->getWorldSpace(reference);
    placement.cell = reference->cell;
    placement.owner = reference;
    placement.position = object->worldPosition;
    placement.rotation.assign(object->worldRotation);
    FUN_140fab970(&placement);
    total = 1;
  }
  SceneNode *node = object->methods->asNode(object);
  if (node && node->name != DAT_1458d4e90) {
    for (unsigned i = 0; i < node->count; ++i)
      total += FUN_14013b930(visitor, node->child(i), form, stage, reference);
  }
  return total;
}
}   // namespace f4m_14013b930

// @f4 0x14013bb60
namespace f4m_14013bb60 {
struct Type{const char* name;Type* parent;};extern Type DAT_146098ca8;extern void* DAT_1458d4e90;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void FUN_14013dc20(Object*);};
struct Walker{void FUN_14013bb60(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&DAT_146098ca8)return o;type=type->parent;}return 0;}
void Walker::FUN_14013bb60(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->FUN_14013dc20(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=DAT_1458d4e90){for(unsigned i=0;i<node->count;++i)FUN_14013bb60(node->children[i],level,result);}}}
}   // namespace f4m_14013bb60

// @f4 0x14013bc50
namespace f4m_14013bc50 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_1458d4e90[];
extern unsigned char DAT_146098cb8[];
int FUN_14013bc50(__int64, __int64, __int64, int, __int64, int);
void FUN_1402eadf0(__int64, __int64, __int64, int, float, __int64);
float FUN_1403f8540(__int64);
unsigned char FUN_141cc00e0(__int64, int);

int FUN_14013bc50(__int64 value, __int64 obj, __int64 value2, int value3, __int64 obj2, int value4)
{
    __int64 ptr;
    __int64 value5;
    unsigned int result;
    __int64 ptr2;
    __int64 value6;
    __int64 ptr3;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    if (obj == 0) {
        return 0;
    }
    ptr = *(__int64*)obj;
    value5 = 0;
    result = (unsigned int)value5;
    ptr2 = ((Callback)*(__int64*)((char*)ptr + 0x10))(obj);
    if (ptr2 != 0) {
        again:
        if (ptr2 != (__int64)DAT_146098cb8) {
            ptr2 = *(__int64*)((char*)ptr2 + 8);
            if (ptr2 != 0) goto again;
            goto done;
        }
        if (FUN_141cc00e0(obj, (unsigned int)(unsigned char)(unsigned int)value3) != 0) {
            value6 = *(__int64*)((char*)obj2 + 0xb8);
            FUN_1402eadf0(value2, value6, obj + 160, (unsigned int)value4, FUN_1403f8540(obj2), value5);
            result = 1;
        }
    }
    done:
    ptr3 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
    if (ptr3 != 0) {
        if (*(__int64*)((char*)ptr3 + 0x10) != *(__int64*)DAT_1458d4e90) {
            if ((unsigned short)value5 < *(unsigned short*)((char*)ptr3 + 0x132)) {
                do {
                    value7 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x128) + (__int64)(unsigned int)value5 * 8);
                    value8 = FUN_14013bc50(value, value7, value2, (unsigned int)value3, obj2, (unsigned int)value4);
                    value9 = *(unsigned short*)((char*)ptr3 + 0x132);
                    value5 = (unsigned int)value5 + 1;
                    result = result + value8;
                } while ((unsigned int)value5 < value9);
            }
        }
    }
    return result;
}
}   // namespace f4m_14013bc50

// @f4 0x14013bd90
namespace f4m_14013bd90 {
// Reference: FNV bhkrigidbody.cpp recursive traversal; target RTTI and filtered callback from disassembly.
struct Type {const char* name;const Type* base;};
extern const Type DAT_146098cb8;
extern void* DAT_1458d4e90;
struct Node {virtual void slot0();virtual void slot1();virtual const Type* GetType();virtual void slot3();virtual Node* GetNode();
void* field008;
void* name;
void* field018;
void* field020;
void* field028;
void* field030;
void* field038;
void* field040;
void* field048;
void* field050;
void* field058;
void* field060;
void* field068;
void* field070;
void* field078;
void* field080;
void* field088;
void* field090;
void* field098;
void* field0a0;
void* field0a8;
void* field0b0;
void* field0b8;
void* field0c0;
void* field0c8;
void* field0d0;
void* field0d8;
void* field0e0;
void* field0e8;
void* field0f0;
void* field0f8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Node** children;unsigned short capacity,count;unsigned int field134;void* field138;unsigned short field140;unsigned char first,last;bool IsKindOf(const Type* wanted){const Type* type=GetType();while(type){if(type==wanted)return true;type=type->base;}return false;}};
struct Context {void FUN_14013dce0(Node*);};
struct Visitor {void FUN_14013bd90(Node*,unsigned int,Context*);};
void Visitor::FUN_14013bd90(Node* object,unsigned int range,Context* context){if(object){if(object->IsKindOf(&DAT_146098cb8)&&range>=object->first&&range<=object->last)context->FUN_14013dce0(object);Node* node=object->GetNode();if(node&&node->name!=DAT_1458d4e90){for(unsigned int i=0;i<node->count;++i)FUN_14013bd90(node->children[i],range,context);}}}
}   // namespace f4m_14013bd90

// @f4 0x14013be80
namespace f4m_14013be80 {
struct Type{const char* name;Type* parent;};extern Type DAT_146098cc8;extern void* DAT_1458d4e90;
struct Node;struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();void FUN_141cc00e0(unsigned char);};
struct Node{unsigned long long unk00,unk08;void* name;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Object** children;unsigned short capacity,count;};
inline Object* AsTarget(Object* object){Type* type=object->GetType();while(type){if(type==&DAT_146098cc8)return object;type=type->parent;}return 0;}
void FUN_14013be80(Object* object,unsigned value){if(object){Object* target=AsTarget(object);if(target)target->FUN_141cc00e0((unsigned char)value);Node* node=object->AsNode();if(node&&node->name!=DAT_1458d4e90){for(unsigned i=0;i<node->count;++i)FUN_14013be80(node->children[i],value);}}}
}   // namespace f4m_14013be80

// @f4 0x14013bf40
namespace f4m_14013bf40 {
struct Type{const char* name;Type* parent;};extern Type DAT_146098cc8;extern void* DAT_1458d4e90;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void FUN_14013dc80(Object*);};
struct Walker{void FUN_14013bf40(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&DAT_146098cc8)return o;type=type->parent;}return 0;}
void Walker::FUN_14013bf40(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->FUN_14013dc80(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=DAT_1458d4e90){for(unsigned i=0;i<node->count;++i)FUN_14013bf40(node->children[i],level,result);}}}
}   // namespace f4m_14013bf40
