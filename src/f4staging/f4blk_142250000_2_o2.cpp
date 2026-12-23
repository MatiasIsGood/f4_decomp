// src/f4staging/f4blk_142250000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142252250
namespace f4m_142252250 {
namespace Scaleform {
namespace GFx {

namespace MovieDataDef {
struct SceneInfo
{
    uint8_t pad0[0x10];
    uint32_t Offset;
    uint32_t NumFrames;
    uint8_t pad18[0x20];
};
}

namespace AS3 {
namespace Instances {
namespace fl_display {

struct LoadTaskData
{
    uint8_t pad0[0x40];
};

struct MovieClip
{
    uint8_t pad0[0x60];
    void* sub60;

    const MovieDataDef::SceneInfo* GetSceneInfo(unsigned int frameNumber) const;
};

}
}
}
}
}

extern "C" Scaleform::GFx::MovieDataDef::SceneInfo* FUN_1421fb720(Scaleform::GFx::AS3::Instances::fl_display::LoadTaskData* task, uint64_t* cnt);

// src: PC_PDB_2019 0x142252250
const Scaleform::GFx::MovieDataDef::SceneInfo* Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetSceneInfo(unsigned int frameNumber) const
{
    void** sub = *(void***)((uint8_t*)this + 0x60);
    void* taskObj = *(void**)((uint8_t*)sub + 0x110);
    void*** taskVtbl = (void***)taskObj;
    int state = ((int (*)(void*))(*taskVtbl)[4])(taskObj);
    if (state == 2)
    {
        uint64_t cnt = 0;
        void*** subVtbl = (void***)sub;
        void* movieData = ((void* (*)(void*))(*subVtbl)[66])(sub);
        void* holder = *(void**)((uint8_t*)movieData + 0x38);
        void* data = *(void**)((uint8_t*)holder + 0x18);
        void* task = *(void**)((uint8_t*)data + 0x40);
        Scaleform::GFx::MovieDataDef::SceneInfo* scenes = FUN_1421fb720((LoadTaskData*)task, &cnt);

        if (cnt)
        {
            uint64_t index = 0;
            uint32_t* fields = (uint32_t*)((uint8_t*)scenes + 0x10);
            do
            {
                uint32_t offset = fields[0];
                if (frameNumber >= offset)
                {
                    uint32_t end = fields[1] + offset;
                    if (frameNumber < end)
                        return scenes + index;
                }
                ++index;
                fields = (uint32_t*)((uint8_t*)fields + 0x38);
            } while (index < cnt);
        }
    }
    return nullptr;
}
}   // namespace f4m_142252250

// @f4 0x142252300
namespace f4m_142252300 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringDH : public String
    {
    public:
        void* pHeap;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            const char* pData;
        };

        class ASString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class MovieDataDef
        {
        public:
            struct SceneInfo
            {
                StringDH Name;
                unsigned long Offset;
                unsigned long NumFrames;
                void* Labels[4];
            };

            class LoadTaskData
            {
            public:
                // GetScenes: unnamed in the symbol map
                SceneInfo* FUN_1421fb720(UPInt* count) const;
            };

            void* unk00[8];
            LoadTaskData* pData;
        };

        // stand-in: the movie def keeps its data def at 0x18
        class MovieDefBindData
        {
        public:
            void* unk00[3];
            MovieDataDef* pDataDef;
        };

        class MovieDefImpl
        {
        public:
            MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }

            void* unk00[7];
            MovieDefBindData* pBindData;
        };

        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 2
            };

            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual CharacterDefType GetType() const;
        };

        class Sprite
        {
        public:
                virtual void vf000();
                virtual void vf008();
                virtual void vf010();
                virtual void vf018();
                virtual void vf020();
                virtual void vf028();
                virtual void vf030();
                virtual void vf038();
                virtual void vf040();
                virtual void vf048();
                virtual void vf050();
                virtual void vf058();
                virtual void vf060();
                virtual void vf068();
                virtual void vf070();
                virtual void vf078();
                virtual void vf080();
                virtual void vf088();
                virtual void vf090();
                virtual void vf098();
                virtual void vf0a0();
                virtual void vf0a8();
                virtual void vf0b0();
                virtual void vf0b8();
                virtual void vf0c0();
                virtual void vf0c8();
                virtual void vf0d0();
                virtual void vf0d8();
                virtual void vf0e0();
                virtual void vf0e8();
                virtual void vf0f0();
                virtual void vf0f8();
                virtual void vf100();
                virtual void vf108();
                virtual void vf110();
                virtual void vf118();
                virtual void vf120();
                virtual void vf128();
                virtual void vf130();
                virtual void vf138();
                virtual void vf140();
                virtual void vf148();
                virtual void vf150();
                virtual void vf158();
                virtual void vf160();
                virtual void vf168();
                virtual void vf170();
                virtual void vf178();
                virtual void vf180();
                virtual void vf188();
                virtual void vf190();
                virtual void vf198();
                virtual void vf1a0();
                virtual void vf1a8();
                virtual void vf1b0();
                virtual void vf1b8();
                virtual void vf1c0();
                virtual void vf1c8();
                virtual void vf1d0();
                virtual void vf1d8();
                virtual void vf1e0();
                virtual void vf1e8();
                virtual void vf1f0();
                virtual void vf1f8();
                virtual void vf200();
                virtual void vf208();
                virtual MovieDefImpl* GetResourceMovieDef() const;

                CharacterDef* GetDef() const { return pDef; }

                void* unk08[33];
                CharacterDef* pDef;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in: the display object is at 0x60
                    class MovieClip
                    {
                    public:
                        Sprite* GetSprite() const { return pDispObj; }
                        const MovieDataDef::SceneInfo* GetSceneInfoByName(const ASString& name) const;

                        void* unk00[12];
                        Sprite* pDispObj;
                    };

                    // src: PC_PDB_2019 0x142252300
                    const MovieDataDef::SceneInfo* MovieClip::GetSceneInfoByName(const ASString& name) const
                    {
                        Sprite* spr = GetSprite();
                        if (spr->GetDef()->GetType() == CharacterDef::Sprite)
                        {
                            UPInt cnt = 0;
                            MovieDataDef::LoadTaskData* pdata = spr->GetResourceMovieDef()->GetDataDef()->pData;
                            const MovieDataDef::SceneInfo* scenes = pdata->FUN_1421fb720(&cnt);
                            for (UPInt i = 0; i < cnt; ++i)
                            {
                                if (strcmp(name.ToCStr(), scenes[i].Name.ToCStr()) == 0)
                                    return &scenes[i];
                            }
                        }
                        return NULL;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142252300

// @f4 0x142252890
namespace f4m_142252890 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned short m88; // +0x88
};


bool FUN_142252890(Object* apArg1)
{
    return (apArg1->m88 != 0);
}
}   // namespace f4m_142252890

// @f4 0x1422528a0
namespace f4m_1422528a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422528a0()
{
    return false;
}
}   // namespace f4m_1422528a0

// @f4 0x1422528b0
namespace f4m_1422528b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool FUN_1422528b0(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1422528b0

// @f4 0x1422528c0
namespace f4m_1422528c0 {
// src: PC_PDB_2019 0x1422528c0

namespace Scaleform
{
    namespace Render
    {
        // An axis-aligned rectangle.
        template <class T>
        class Rect
        {
        public:
            // src: PC_PDB_2019 0x1422528c0
            T Height() const
            {
                return y2 - y1;
            }

        private:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template class Rect<long>;
    }
}
}   // namespace f4m_1422528c0

// @f4 0x1422528d0
namespace f4m_1422528d0 {
void FUN_142250100(void* self);

void FUN_1422528d0(void* self, uint8_t flag)
{
    if (flag)
        return;
    FUN_142250100(self);
}
}   // namespace f4m_1422528d0

// @f4 0x1422528e0
namespace f4m_1422528e0 {
void FUN_14224fe60(void* object, int value, int flags);

void FUN_1422528e0(void* object, uint8_t flag)
{
    if (!flag)
        FUN_14224fe60(object, 0, 0);
}
}   // namespace f4m_1422528e0

// @f4 0x142252a10
namespace f4m_142252a10 {
void FUN_142250440(void* self);

void FUN_142252a10(void* self, uint8_t flag)
{
    if (flag)
        return;
    FUN_142250440(self);
}
}   // namespace f4m_142252a10

// @f4 0x142252a20
namespace f4m_142252a20 {
void FUN_142250520(void* self);

void FUN_142252a20(void* self, uint8_t flag)
{
    if (flag)
        return;
    FUN_142250520(self);
}
}   // namespace f4m_142252a20

// @f4 0x142252a30
namespace f4m_142252a30 {
typedef uint64_t (*Callback1R)(uint64_t);
extern void FUN_14207dbd0(uint64_t, uint64_t);
extern uint64_t FUN_1420a0940(uint64_t);
extern void FUN_1422506f0(void);

void FUN_142252a30(int64_t *argument1,char argument2)
{
  int64_t value1;
  char value2;
  uint64_t value3;

  if (argument2 == '\0') {
    FUN_1422506f0();
    value1 = argument1[0xc];
    value3 = FUN_1420a0940((uint64_t)(value1 + (uint64_t)*(uint8_t *)(value1 + 0x6d) * 4));
    FUN_14207dbd0((uint64_t)(value3), (uint64_t)(value1));
  }
  value2 = (char)(((Callback1R)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1)));
  if (value2 != '\0') {
    *(uint16_t *)(argument1[0xc] + 0x6a) = *(uint16_t *)(argument1[0xc] + 0x6a) | 0x800;
  }
  return;
}
}   // namespace f4m_142252a30

// @f4 0x142252b20
namespace f4m_142252b20 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142252b20()
{
    return true;
}
}   // namespace f4m_142252b20

// @f4 0x142252b30
namespace f4m_142252b30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142252b30()
{
    return false;
}
}   // namespace f4m_142252b30

// @f4 0x142252b40
namespace f4m_142252b40 {
void FUN_1420c6730();

bool FUN_142252b40(void* ptr)
{
    return ptr == (void*)&FUN_1420c6730;
}
}   // namespace f4m_142252b40

// @f4 0x142252b50
namespace f4m_142252b50 {
bool FUN_142252b50(uint32_t value)
{
    return value - 0x19 <= 1;
}
}   // namespace f4m_142252b50

// @f4 0x142252b60
namespace f4m_142252b60 {
struct Record_142252b60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned char value;
};
unsigned char FUN_142252b60(const Record_142252b60* record)
{
    return record->value;
}
}   // namespace f4m_142252b60

// @f4 0x142252b70
namespace f4m_142252b70 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


bool FUN_142252b70(Object* apArg1)
{
    return ((apArg1->mb8 & 0x600) == 0x600);
}
}   // namespace f4m_142252b70

// @f4 0x142252b90
namespace f4m_142252b90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb2c0[];
Object2* FUN_142080150(void*, void*);
void FUN_142246ed0(Object2*, void*);

void* FUN_142252b90(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edb2c0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252b90

// @f4 0x142252c00
namespace f4m_142252c00 {
void *FUN_142080150(void *key);
void *FUN_1422a9070(void *parent, void *key);

void **FUN_142252c00(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1422a9070(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142252c00

// @f4 0x142252c50
namespace f4m_142252c50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* FUN_142252c50(void* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68u];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern bool DAT_142edb5d0[];
Object2* FUN_142080150(void*, void*) throw();
void FUN_142246ed0(Object2*, void*) throw();
void* Object::FUN_142252c50(void* apArg2)
{
    Object2* __restrict result = FUN_142080150(apArg2, apArg2);
    if (nullptr != result)
    {
        FUN_142246ed0(result, apArg2);
        (&this->m0)[0] = result;
        result->m0 = DAT_142edb5d0;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        return this;
    }
    this->m0 = result;
    return this;
}
}   // namespace f4m_142252c50

// @f4 0x142252cd0
namespace f4m_142252cd0 {
extern "C" const void* const DAT_142edb450[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    explicit BitmapData(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142edb450;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
        bool* flag = &flag60;
        *flag = 1;
        field64 = 0;
    }

private:
    double x;
    double y;
    double z;
    double w;
    bool flag60;
    int field64;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    static Pickable<Instances::fl_display::BitmapData> MakeInstance(BitmapData& t);
};

// src: PC_PDB_2019 0x142252cd0
Pickable<Instances::fl_display::BitmapData> BitmapData::MakeInstance(BitmapData& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::BitmapData>(
        storage ? new (storage) Instances::fl_display::BitmapData(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142252cd0

// @f4 0x142252d50
namespace f4m_142252d50 {
void *FUN_142080150(void *key);
void *FUN_142246ed0(void *parent, void *key);

void **FUN_142252d50(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_142246ed0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142252d50

// @f4 0x142252da0
namespace f4m_142252da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbe60[];
Object* FUN_142080150(void*, void*);
void FUN_142246ed0(Object*, void*);

void* FUN_142252da0(Object2* apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        result->m70 = 0;
        result->m0 = DAT_142edbe60;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252da0

// @f4 0x142252e20
namespace f4m_142252e20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object3* m28;
    uint8_t pad30[0x10];
    unsigned int m40;
    uint8_t pad44[0x4];
    void* m48;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10;
};

struct Object5
{
    uint8_t pad0[0x208];
    Object6* m208;
};

struct Object6
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object7
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142edc9b0[];
Object* FUN_142080150(void*, void*);
void FUN_142166f40(Object*, void*);

void* FUN_142252e20(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = (Object*)FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        Object3* value3 = result->m28;
        result->m40 = 0xffffffff;
        apArg1->m0 = result;
        result->m0 = DAT_142edc9b0;
        unsigned char* hoist0 = &value3->m80->m10->m208->m40;
        result->m48 = hoist0;
        Object7* sub = (Object7*)hoist0;
        ++(&sub->m18)[0];
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252e20

// @f4 0x142252f30
namespace f4m_142252f30 {
extern "C" const void* const DAT_142edd1a0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

class ASStringManager
{
public:
    __declspec(nothrow) ASStringNode* CreateStringNode(const char* str);
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_display { class GraphicsPath; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    static Pickable<Instances::fl_display::GraphicsPath> MakeInstance(GraphicsPath& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    __forceinline explicit GraphicsPath(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142edd1a0;
        field40 = 0;
        field48 = 0;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        ASStringNode* node = mgr->CreateStringNode("evenOdd");
        field50 = node;
        ++node->RefCount;
    }

private:
    __int64 field40;
    __int64 field48;
    ASStringNode* field50;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142252f30
Pickable<Instances::fl_display::GraphicsPath> GraphicsPath::MakeInstance(GraphicsPath& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::GraphicsPath>(
        storage ? new (storage) Instances::fl_display::GraphicsPath(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142252f30

// @f4 0x142252fd0
namespace f4m_142252fd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142edb760[];
Object2* FUN_142080150(void*, void*);
void FUN_142246ed0(Object2*, void*);

void* FUN_142252fd0(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edb760;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252fd0
