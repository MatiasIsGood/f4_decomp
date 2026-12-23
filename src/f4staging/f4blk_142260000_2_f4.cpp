// src/f4staging/f4blk_142260000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142262000
namespace f4m_142262000 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}
}

struct ASStringNode {
    const char* text;
    class ASStringManager* manager;
    ASStringNode* lowerCase;
    unsigned int refCount;

    void ReleaseNode();
    void Release() {
        if (--refCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
    ASStringNode* node;

public:
    ~ASString() { node->Release(); }
};

class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class AvmButtonBase;

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();

    AS3::Instances::fl_display::DisplayObject* GetAS3DisplayObject() const {
        auto object = reinterpret_cast<uintptr_t>(as3Strong ? as3Strong : as3Raw);
        if (object & 1) {
            --object;
        }
        return reinterpret_cast<AS3::Instances::fl_display::DisplayObject*>(object);
    }

private:
    AS3::Instances::fl_display::DisplayObject* as3Raw;
    AS3::Instances::fl_display::DisplayObject* as3Strong;
};

class DisplayObjectBase {
public:
    AvmDisplayObjBase* GetAvmObj() {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * avmOffset);
    }

private:
    unsigned char displayState[0x6D];
    unsigned char avmOffset;
};

class DisplayObjContainer : public DisplayObjectBase {
public:
    DisplayObjectBase* GetChildAt(unsigned int index) const;
};

class AvmDisplayObjContainerBase {
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {
class VM {
public:
    enum ErrorID { eIndexOutOfRangeError = 2006 };

    class Error {
        ErrorID id;
        ASString message;

    public:
        Error(ErrorID id, VM& vm);
    };

    void ThrowSecurityError(const Error& error);
};

class Traits {
    unsigned char traitsState[0x80];
    VM* vm;

public:
    VM& GetVM() const { return *vm; }
};

template <int Stat>
class RefCountBaseGC {
    unsigned char gcState[0x20];
    mutable unsigned long refCount;

    void ReleaseInternal() const;

public:
    void Release() const {
        if (refCount & 0x3FFFFF) {
            --refCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
    Traits* traits;

protected:
    VM& GetVM() const { return traits->GetVM(); }
};

template <class T>
class SPtr {
    T* pointer;

public:
    SPtr<T>& SetPtr(T* next);

    void Clear() {
        if (pointer) {
            if (reinterpret_cast<uintptr_t>(pointer) & 1) {
                pointer = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pointer) - 1);
            } else {
                pointer->Release();
            }
            pointer = nullptr;
        }
    }
};

class AvmInteractiveObj {
    unsigned char avatarState[0x40];

public:
    virtual ~AvmInteractiveObj();
};

class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase {
public:
    DisplayObjectBase* RemoveChildAt(unsigned int index);
};

namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
    unsigned char instanceState[0x30];

protected:
    GFx::DisplayObjectBase* pDispObj;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void removeChildAt(SPtr<DisplayObject>& result, long index);
};

// src: PC_PDB_2019 0x142262000
void DisplayObjectContainer::removeChildAt(SPtr<DisplayObject>& result, long index) {
    auto* container = static_cast<GFx::DisplayObjContainer*>(pDispObj);
    result.Clear();
    auto* avatar = container ? static_cast<AvmDisplayObjContainer*>(container->GetAvmObj()->ToAvmDispContainerBase())
                             : nullptr;
    GFx::DisplayObjectBase* child = container->GetChildAt(index);
    if (child) {
        if (child->GetAvmObj()->GetAS3DisplayObject()) {
            result.SetPtr(child->GetAvmObj()->GetAS3DisplayObject());
        }
        avatar->RemoveChildAt(index);
    } else {
        VM& vm = GetVM();
        vm.ThrowSecurityError(VM::Error(VM::eIndexOutOfRangeError, vm));
    }
}
}
}
}
}
}
}   // namespace f4m_142262000

// @f4 0x1422629c0
namespace f4m_1422629c0 {
extern void FUN_1420c6790(void *), FUN_1420c6890(void *), FUN_1420c6b30(void *),
    FUN_14210ecb0(void *);
extern void FUN_142081560(void *, void *), FUN_14219ad70(void *, const void *);
extern void *FUN_1421fb720(void *, size_t *),
    *FUN_1420a2ef0(void *, const void *, void *);
extern bool FUN_1420dbef0(void *, void *, void *, unsigned, const void *);
namespace Scaleform {
template <class T> class Pickable {
public:
  T *p;
  Pickable(T *v) : p(v) {}
};
namespace GFx {
struct SceneInfo {
  char data[56];
};
struct MovieDataDef {
  char movieState[64];
  void *pData;
};
struct BindTaskData {
  char bindState[24];
  MovieDataDef *pDataDef;
};
struct MovieDef {
  char prefix[56];
  BindTaskData *pBindData;
};
struct Timeline {
  struct Methods {
    void *prefix[4];
    unsigned (*GetType)(Timeline *);
  } *methods;
};
struct DisplaySprite {
  struct Methods {
    void *prefix[66];
    MovieDef *(*GetMovieDef)(DisplaySprite *);
  } *methods;
  unsigned RefCount;
  char state[260];
  Timeline *pDef;
};
namespace AS3 {
class Object {
public:
  char header[32];
  unsigned RefCount;
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      FUN_1420c6790(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *p;
  SPtr() : p(0) {}
  ~SPtr() { release(); }
  void release() {
    if (p) {
      size_t a = reinterpret_cast<size_t>(p);
      if (a & 1)
        p = reinterpret_cast<T *>(a - 1);
      else
        p->Release();
    }
  }
  void pick(T *q) {
    if (q != p) {
      release();
      p = q;
    }
  }
};
class Value {
public:
  unsigned Flags;
  void *Bonus, *v1, *v2;
  Value() : Flags(0), Bonus(0) {}
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        FUN_1420c6b30(this);
      else
        FUN_1420c6890(this);
    }
  }
};
namespace Instances {
namespace fl {
class Array : public Object {
public:
  char state[28];
  char sparseArray;
};
} // namespace fl
} // namespace Instances
struct VM {
  char vmState[416];
  void *domain;
  Pickable<Instances::fl::Array> MakeArray() const;
};
struct Traits {
  char fields[128];
  VM *pVM;
};
namespace Instances {
namespace fl_display {
class Scene : public Object {
public:
  char state[28];
  SceneInfo *pScene;
  DisplaySprite *pSprite;
};
class MovieClip {
  char header[40];
  Traits *pTraits;
  char displayState[48];
  DisplaySprite *pDispObj;
  struct StringData {
    const char *text;
    size_t length;
    template <size_t N>
    StringData(const char (&t)[N]) : text(t), length(N - 1) {}
  };
  void *lookup(const StringData &name) {
    VM *vm = pTraits->pVM;
    return FUN_1420a2ef0(vm, &name, vm->domain);
  }

public:
  void scenesGet(SPtr<fl::Array> &);
};
// src: PC_PDB_2019 0x1422629c0
void MovieClip::scenesGet(SPtr<fl::Array> &result) {
  VM *vm = pTraits->pVM;
  DisplaySprite *sprite = pDispObj;
  result.pick(vm->MakeArray().p);
  if (sprite->pDef->methods->GetType(sprite->pDef) == 2) {
    size_t cnt = 0;
    MovieDataDef *definition =
        sprite->methods->GetMovieDef(sprite)->pBindData->pDataDef;
    void *loadData = definition->pData;
    SceneInfo *scenes = static_cast<SceneInfo *>(FUN_1421fb720(loadData, &cnt));
    void *cls = lookup(StringData("flash.display.Scene"));
    for (size_t i = 0; i < cnt; ++i) {
      SPtr<Scene> scene;
      FUN_1420dbef0(vm, &scene, cls, 0, 0);
      scene.p->pScene = &scenes[i];
      Value v;
      FUN_142081560(&v, scene.p);
      FUN_14219ad70(&result.p->sparseArray, &v);
    }
  } else {
    VM *asvm = pTraits->pVM;
    void *cls = lookup(StringData("flash.display.Scene"));
    SPtr<Scene> scene;
    FUN_1420dbef0(asvm, &scene, cls, 0, 0);
    Scene *target = scene.p;
    DisplaySprite *p = pDispObj;
    if (p)
      ++p->RefCount;
    if (target->pSprite)
      FUN_14210ecb0(target->pSprite);
    target->pSprite = p;
    Value v;
    FUN_142081560(&v, scene.p);
    FUN_14219ad70(&result.p->sparseArray, &v);
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422629c0

// @f4 0x142262c50
namespace f4m_142262c50 {
namespace Scaleform { namespace Render { class DrawableImage { public: void Scroll(int x, int y); }; } }

namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

	namespace GFx
	{
		class ASStringNode
		{
		public:
			void ReleaseNode();
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eInvalidBitmapData = 2015 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

			};

			void FUN_1420d83e0(VM* vm, const VM::Error& e);  // VM::ThrowArgumentError

			class Value;

			struct Traits
			{
				uint8_t unk00[0x80];
				VM* pVM;  // 80
				VM& GetVM() const { return *pVM; }
			};

			namespace Instances
			{
				namespace fl_display
				{
					class BitmapData
					{
					public:
						Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* data);
						void scroll(const Value& result, long x, long y);
						VM& GetVM() const { return pTraits->GetVM(); }
						uint8_t unk00[0x28];
						Traits* pTraits;  // 28
					};

					// src: PC_PDB_2019 0x142262c50
					void BitmapData::scroll(const Value&, long x, long y)
					{
						Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
						if (!image) {
							VM& vm = GetVM();
							FUN_1420d83e0(&vm, VM::Error(VM::eInvalidBitmapData, vm));
							return;
						}
						image->Scroll(x, y);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142262c50
