// src/f4staging/f4blk_142ab0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142ab3660
namespace f4m_142ab3660 {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace f4m_142ab3660

// @f4 0x142ab3df0
namespace f4m_142ab3df0 {
// A pooled, case-insensitive string handle.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

class BShkNonTransformController;
class BGShkMatFadeController;

// Creates objects of one interface.  src: RTTI
template <class Interface>
struct IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

// Creates a Derived as its Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
};

// The registry of creators by name.  src: RTTI
template <class Key, class Interface, int32_t Size>
class BSTCreateFactoryManager;

// The name map inside the creator registry.
struct CreatorMap;

struct CreatorRegistry {
    void* vtable;
    CreatorMap* map;
};

CreatorRegistry* FUN_140667840();
void FUN_140667bb0(void* map, const BSFixedString& name, void* const& creator);

// A creator that registers itself under its name when constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const BSFixedString& name) {
        void* creator = this;
        FUN_140667bb0(reinterpret_cast<char*>(FUN_140667840()) + 8, name, creator);
    }
};

// The registered creator of one class.  src: RTTI
template <class Object, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager> {
public:
    AutoRegisterCreator(const BSFixedString& name)
        : AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager>(name) {}
};

typedef AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32> >
    FadeControllerCreator;

extern char DAT_145ad6a40[8];

// Constructs the creator in its static storage.
inline void ConstructCreator(void* storage, const BSFixedString& name) {
    new (storage) FadeControllerCreator(name);
}

void FUN_142be7f60();
void FUN_142936bcc(void (*function)());

// Registers the "hkFade" controller creator at start-up and its destructor for exit.
void FUN_142ab3df0() {
    ConstructCreator(DAT_145ad6a40, BSFixedString("hkFade"));
    FUN_142936bcc(FUN_142be7f60);
}
}   // namespace f4m_142ab3df0
