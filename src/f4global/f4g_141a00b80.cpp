#include "hkPlanarPrelude.h"
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
extern int FUN_141a55fc0(void *s);
extern class hkQsTransformf &FUN_141a00ae0(void *L,
                                           class hkQsTransformf const &a);
extern bool FUN_141a00fc0(void *L, int i);
extern class hkQsTransformf &FUN_141a00f60(void *L, int i);
extern bool FUN_1419fe060(void *L, int i);
extern class hkVector4f &FUN_1419fdf90(void *L, int i);
extern bool FUN_1419ff160(void *L, int i);
extern class hkQuaternionf &FUN_1419ff100(void *L, int i);
extern int FUN_141a56040(void *s, int index);
extern float FUN_1419fbe90(void *L, int i);
extern void FUN_14169a0a0(hkQuaternionf *self, class hkVector4f const &axis,
                          float angle);
extern bool FUN_1419fbeb0(void *L, int i);
extern int FUN_141a0f9b0(void *s, char const *fmt, ...);
extern const hkQsTransformf DAT_1438314c0;
extern const char DAT_142df2f00[];
namespace hkbInternal {
struct lua_State;
}
class hkbLuaBase {
public:
  static int hkQsTransform_new(hkbInternal::lua_State *);
};
// src: PC_PDB_2019 0x141a00b80
int hkbLuaBase::hkQsTransform_new(hkbInternal::lua_State *L) {
  int argc = FUN_141a55fc0(L);
  if (argc == 0)
    FUN_141a00ae0(L, DAT_1438314c0);
  else if (argc == 1) {
    if (FUN_141a00fc0(L, 1))
      FUN_141a00ae0(L, FUN_141a00f60(L, 1));
    else if (FUN_1419fe060(L, 1)) {
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_translation = FUN_1419fdf90(L, 1);
    } else if (FUN_1419ff160(L, 1)) {
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_rotation = FUN_1419ff100(L, 1);
    } else
      FUN_141a0f9b0(L, DAT_142df2f00);
  } else if (argc == 2) {
    if (FUN_141a56040(L, 2)) {
      hkVector4f axis = FUN_1419fdf90(L, 1);
      float angle = FUN_1419fbe90(L, 2);
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      FUN_14169a0a0(&t.m_rotation, axis, angle);
    } else if (FUN_1419ff160(L, 2)) {
      hkVector4f pos = FUN_1419fdf90(L, 1);
      hkQuaternionf rot = FUN_1419ff100(L, 2);
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_translation = pos;
      t.m_rotation = rot;
    } else
      FUN_141a0f9b0(L, DAT_142df2f00);
  } else if (argc == 3) {
    if (FUN_141a56040(L, 1)) {
      float z = FUN_1419fbe90(L, 3);
      float y = FUN_1419fbe90(L, 2);
      float x = FUN_1419fbe90(L, 1);
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_translation.set(x, y, z);
    } else if (FUN_1419fe060(L, 1) && FUN_1419fe060(L, 2) &&
               FUN_1419fbeb0(L, 3)) {
      hkVector4f axis = FUN_1419fdf90(L, 2);
      float angle = FUN_1419fbe90(L, 3);
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_translation = FUN_1419fdf90(L, 1);
      FUN_14169a0a0(&t.m_rotation, axis, angle);
    } else if (FUN_1419fe060(L, 1) && FUN_1419fe060(L, 2) &&
               FUN_1419fe060(L, 3)) {
      hkVector4f pos = FUN_1419fdf90(L, 1);
      hkQuaternionf rot = FUN_1419ff100(L, 2);
      hkVector4f scale = FUN_1419fdf90(L, 3);
      hkQsTransformf &t = FUN_141a00ae0(L, DAT_1438314c0);
      t.m_translation = pos;
      t.m_rotation = rot;
      t.m_scale = scale;
    } else
      FUN_141a0f9b0(L, DAT_142df2f00);
  } else if (argc == 4) {
    hkQuaternionf rot;
    rot.m_vec.set(FUN_1419fbe90(L, 1), FUN_1419fbe90(L, 2), FUN_1419fbe90(L, 3),
                  FUN_1419fbe90(L, 4));
    FUN_141a00ae0(L, DAT_1438314c0).m_rotation = rot;
  } else
    FUN_141a0f9b0(L, DAT_142df2f00);
  return 1;
}
