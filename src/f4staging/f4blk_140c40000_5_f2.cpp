// src/f4staging/f4blk_140c40000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140c452b0
namespace f4m_140c452b0 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uintptr_t HashKey() const { return reinterpret_cast<uintptr_t>(data); }

private:
    const char* data;
};

extern "C" const BSFixedString DAT_145a69d10;
extern "C" const BSFixedString DAT_145a69d28;
namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed); }

template <class Key, class Value> class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* found = nullptr;
        const Entry* entry = entries ? entries + (crc & (capacity - 1)) : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return found;
    }

    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

namespace Json { class Value; }
class BSBinarySerializer;

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyValue* member = nullptr;
        memberMap.GetAt(key, member);
        return static_cast<PipboyPrimitiveValue<T>*>(member);
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*> memberMap;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class PipboyArray : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T>* GetPrimitiveMember(unsigned index)
    {
        return static_cast<PipboyPrimitiveValue<T>*>(children[index]);
    }

private:
    BSTArray<PipboyValue*> children;
};

class PlayerCamera {
public:
    bool IsInAutoVanityMode() const { return QCameraEquals(1); }

private:
    bool QCameraEquals(unsigned cameraState) const;
};

extern "C" PlayerCamera* DAT_1458ceb28;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;

class PipboyStatusData {
public:
    void Update();

private:
    bool IsInAnimation() const;

    unsigned char statusState[0xd0];
    PipboyObject* status;
    PipboyArray* effectColor;
};

// src: PC_PDB_2019 0x140c452b0
void PipboyStatusData::Update()
{
    PipboyPrimitiveValue<bool>* animationValue = status->GetPrimitiveMember<bool>(DAT_145a69d10);
    animationValue->SetValue(IsInAnimation());

    const bool inAutoVanity = DAT_1458ceb28 && DAT_1458ceb28->IsInAutoVanityMode();
    status->GetPrimitiveMember<bool>(DAT_145a69d28)->SetValue(inAutoVanity);

    effectColor->GetPrimitiveMember<float>(0)->SetValue(fPipboyEffectColorR.uValue.f);
    effectColor->GetPrimitiveMember<float>(1)->SetValue(fPipboyEffectColorG.uValue.f);
    effectColor->GetPrimitiveMember<float>(2)->SetValue(fPipboyEffectColorB.uValue.f);
}
}   // namespace f4m_140c452b0
