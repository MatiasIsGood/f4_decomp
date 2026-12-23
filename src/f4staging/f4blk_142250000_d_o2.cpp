// src/f4staging/f4blk_142250000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225d0b0
namespace f4m_14225d0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225d0d0(void*, Object*);

void* FUN_14225d0b0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225d0d0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d0b0

// @f4 0x14225d400
namespace f4m_14225d400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225d420(void*, Object*);

void* FUN_14225d400(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225d420(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d400

// @f4 0x14225d620
namespace f4m_14225d620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225d640(void*, Object*);

void* FUN_14225d620(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225d640(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d620

// @f4 0x14225d7f0
namespace f4m_14225d7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225d810(void*, Object*);

void* FUN_14225d7f0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225d810(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d7f0

// @f4 0x14225d970
namespace f4m_14225d970 {
typedef uint64_t code_t(...);

uint64_t FUN_14205fb80(uint64_t, int, uint64_t);
uint64_t FUN_142088350(uint64_t, uint64_t, uint64_t);
void FUN_142093d60(int64_t a1,int a2);
void FUN_1420c3600(int64_t a1);
void FUN_1420c6c60(int64_t a1,int a2,int64_t a3);
uint64_t FUN_1420d83e0(uint64_t, uint64_t);
void FUN_1421aca00(void*);
uint64_t
FUN_142251d90(int64_t a1,int64_t *a2,int64_t a3,uint32_t *a4,uint32_t *a5);
int64_t FUN_142252250(int64_t a1,uint32_t a2);

void FUN_14225d970(int64_t a1,uint64_t a2,uint32_t *a3,uint64_t a4)
{
  uint8_t *pb2;
  int64_t *pl3;
  uint64_t u4;
  int64_t l5;
  char c6;
  uint32_t u7;
  int i8;
  uint64_t u9;
  char *pc10;
  uint8_t h8 [4];
  int h18 [2];
  int s28 [2];
  struct { uint8_t m0[8]; int64_t m8; } s20;

  pl3 = *(int64_t **)(a1 + 0x60);
  if ((*a3 & 0x1f) == 10) {
    c6 = (char)(FUN_142251d90(a1,pl3,(int64_t)(a3),(uint32_t *)(a4),(uint32_t *)(h18)));
    if (c6 == '\0') {
      u7 = (uint32_t)((**(code_t **)(*pl3 + 0x358))(pl3));
      FUN_142252250(a1,u7);
      u4 = *(uint64_t *)(*(int64_t *)(a1 + 0x28) + 0x80);
      u9 = FUN_14205fb80((uint64_t)(s20.m0),0x83d,u4);
      FUN_1420d83e0(u4,u9);
      uint8_t* node = (uint8_t*)s20.m8;
      if (--*(int*)(node + 0x18) == 0) {
        FUN_1421aca00(node);
      }
      return;
    }
  }
  else {
    pc10 = (char *)FUN_142088350((uint64_t)(a3),(uint64_t)(h8),(uint64_t)(s28));
    if (*pc10 == '\0') {
      return;
    }
    h18[0] = s28[0] + -1;
  }
  l5 = *(int64_t *)(*(int64_t *)(a1 + 0x28) + 0x80);
  i8 = (int)((**(code_t **)(*pl3 + 0x358))(pl3));
  if (h18[0] != i8) {
    FUN_1420c6c60(*(uint64_t *)(l5 + 0x2d0),3,*(uint64_t *)(a1 + 0x60));
    (**(code_t **)(*pl3 + 0x370))(pl3,h18[0]);
  }
  (**(code_t **)(*pl3 + 0x390))(pl3,0);
  FUN_1420c3600(*(uint64_t *)(l5 + 0x2d0));
  if ((*(uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470) & 1) == 0) {
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 | 1;
    FUN_142093d60(*(uint64_t *)(l5 + 0x2d0),0);
    FUN_142093d60(*(uint64_t *)(l5 + 0x2d0),1);
    FUN_142093d60(*(uint64_t *)(l5 + 0x2d0),3);
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 & 0xfe;
  }
  return;
}
}   // namespace f4m_14225d970

// @f4 0x14225dc80
namespace f4m_14225dc80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225dca0(void*, Object*);

void* FUN_14225dc80(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225dca0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225dc80

// @f4 0x14225dca0
namespace f4m_14225dca0 {
// src: PC_PDB_2019 0x14225dca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base)
    template <class Type, int StatId>
    class RefCountBaseNTS : public RefCountNTSImpl
    {
    };

    // src: PDB 1.10.155 (member, operator->, conversion, assignment); the library declares the assignment forced inline (SF_INLINE)
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type* object)
        {
            if (object)
            {
                object->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = object;
            return *this;
        }

        Type* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DrawingContext : public RefCountBaseNTS<DrawingContext, 322>
        {
        };

        // src: PDB 1.10.155 (virtual slot 83; the rest are unnamed placeholders)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual DrawingContext* GetDrawingContext();
        };

        namespace AS3
        {
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* collector,
                                             void (*visit)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, AddRef, Release, Set, operator=, operator->, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(const SPtr& source) { return Set(source); }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;
            class VM;
            class Class;

            // src: PDB 1.10.155 (members, GetVM, virtual slots 3-19)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknownSlot018();
                virtual void unknownSlot020();
                virtual void unknownSlot028();
                virtual void unknownSlot030();
                virtual void unknownSlot038();
                virtual void unknownSlot040();
                virtual void unknownSlot048();
                virtual void unknownSlot050();
                virtual void unknownSlot058();
                virtual void unknownSlot060();
                virtual void unknownSlot068();
                virtual void unknownSlot070();
                virtual void unknownSlot078();
                virtual void unknownSlot080();
                virtual void unknownSlot088();
                virtual void unknownSlot090();
                virtual void unknownSlot098();

                VM& GetVM() const;

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            class VM
            {
            };

            // src: PDB 1.10.155 (member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& object, Object* classObject, unsigned int argCount = 0,
                                       const Value* args = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(object), classObject, argCount, args);
                }

                uint8_t unknown000[0x2d8];
                SPtr<Class> GraphicsClass;

            private:
                bool _constructInstance(SPtr<Object>& object, Object* classObject, unsigned int argCount,
                                        const Value* args);
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class LoaderInfo;

                    // src: PDB 1.10.155 (base, members, virtual slot 20)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class Graphics : public fl::Object
                    {
                    public:
                        Ptr<GFx::DrawingContext> pDrawing;
                        GFx::DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (base, member, graphicsGet)
                    class Shape : public DisplayObject
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        void graphicsGet(SPtr<Graphics>& result);

                        SPtr<Graphics> pGraphics;
                    };

                    // the drawing object is made on first use and tied to the stage object's drawing context
                    void Shape::graphicsGet(SPtr<Graphics>& result)
                    {
                        if (!pDispObj)
                        {
                            CreateStageObject();
                        }
                        if (!pGraphics)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            if (vm.ConstructInstance(pGraphics, vm.GraphicsClass))
                            {
                                pGraphics->pDrawing = pDispObj->GetDrawingContext();
                                pGraphics->pDispObj = pDispObj;
                            }
                        }
                        result = pGraphics;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225dca0

// @f4 0x14225ddb0
namespace f4m_14225ddb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225ddd0(void*, Object*);

void* FUN_14225ddb0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225ddd0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225ddb0

// @f4 0x14225ddd0
namespace f4m_14225ddd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x30];
    Object4* m60;
    uint8_t pad68[0x10];
    void* m78;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x2d8];
    void* m2d8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual Object6* vf83();
};

struct Object5
{
    Object7* m0;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    void* m48;
};

struct Object8
{
    Object9* m0;
};

struct Object9
{
    uint8_t pad0[0x20];
    int m20;
};

void FUN_1420c6790(void*);
unsigned char FUN_1420dbef0(void*, void*, void*, int, __int64);
void FUN_14210ecb0(void*);

void FUN_14225ddd0(Object* apArg1, Object8* apArg2)
{
    Object5* value7 = (Object5*)&apArg1->m78;
    if (apArg1->m78 == 0)
    {
        unsigned char result = FUN_1420dbef0(apArg1->m28->m80, &apArg1->m78, apArg1->m28->m80->m2d8, 0, 0);
        if (result != 0)
        {
            Object5* sub = (Object5*)&apArg1->m78;
            Object7* value3 = sub->m0;
            Object6* result2 = (Object6*)apArg1->m60->vf83();
            if (result2 != 0)
            {
                ++result2->m8;
            }
            if (value3->m40 != 0)
            {
                FUN_14210ecb0(value3->m40);
            }
            (&value3->m40)[0] = result2;
            (&((Object5*)&apArg1->m78)->m0->m48)[0] = apArg1->m60;
        }
    }
    if ((void*)value7 != (void*)apArg2)
    {
        if (value7->m0 != 0)
        {
            value7->m0->m20 = (value7->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Object9*)((uint8_t*)apArg2->m0 - 1);
                apArg2->m0 = (Object9*)value7->m0;
                return;
            }
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* value10 = apArg2->m0;
                apArg2->m0->m20 = apArg2->m0->m20 - 1;
                FUN_1420c6790(value10);
            }
        }
        apArg2->m0 = (Object9*)value7->m0;
    }
}
}   // namespace f4m_14225ddd0

// @f4 0x14225ded0
namespace f4m_14225ded0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1422278c0();

void FUN_14225ded0(void)
{
    FUN_1422278c0();
    return;
}
}   // namespace f4m_14225ded0

// @f4 0x14225df50
namespace f4m_14225df50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual double unknown180();
};

} }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

} } } } }

void FUN_14225df50(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* object, double& result)
{
    result = object->pDispObj->unknown180();
}
}   // namespace f4m_14225df50

// @f4 0x14225df70
namespace f4m_14225df70 {
void FUN_14210ecb0(void*);

struct ZeroSlot
{
    volatile int value;
};

void FUN_14225df70(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            FUN_14210ecb0(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x38)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace f4m_14225df70
