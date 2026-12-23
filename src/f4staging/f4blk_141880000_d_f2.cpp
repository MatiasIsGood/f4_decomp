// src/f4staging/f4blk_141880000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188d1b0
namespace f4m_14188d1b0 {
extern void FUN_1416550a0(void *dst, const void *src, int n) throw();

template <typename T> class hkLocalBuffer {
public:
  hkLocalBuffer(int size) throw() : m_size(size) { m_data = hkAllocateStack<T>(size); }
  ~hkLocalBuffer() throw() { hkDeallocateStack<T>(m_data, m_size); }
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }

protected:
  T *m_data;
  int m_size;
};

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  class ConstTrack {
  public:
    const hkReal *getDataReal() const { return m_data; }
    const hkInt8 *getIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<const hkInt8 *>(m_data) + numDataBytes;
    }
    const TrackHeader *getTrackHeader() const { return m_header; }
    int getNumData() const { return m_header->m_numData; }

  protected:
    TrackHeader *m_header;
    hkReal *m_data;
  };
  class Track : public ConstTrack {
  public:
    Track(TrackHeader *header, hkReal *data);
    hkReal *accessDataReal() { return m_data; }
    hkInt8 *accessIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<hkInt8 *>(m_data) + numDataBytes;
    }
    void setNumData(hkInt16 numData) { m_header->m_numData = numData; }
  };
};

class hkbGeneratorOutputUtils {
private:
  static void blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights, bool overlay);
};

extern int FUN_141655100(const void *buf1, const void *buf2, int n) throw();

static inline bool indicesMatch(int numA, int numB, const hkInt8 *a, const hkInt8 *b, int capacity)
{
  bool match = false;
  if (numA == numB)
    match = FUN_141655100(a, b, capacity) == 0;
  return match;
}

// src: PC_PDB_2019 0x14188d1b0
void hkbGeneratorOutputUtils::blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights,
                                                  bool overlay)
{
  const int numDataIn = trackIn.getNumData();
  if (numDataIn == 0 || weight == 0.0f)
    return;

  const int numDataInOut = trackInOut.getNumData();
  const int capacity = trackIn.getTrackHeader()->m_capacity;
  const int numReals = trackIn.getTrackHeader()->m_elementSizeBytes >> 2;
  const hkInt8 *indicesIn = trackIn.getIndices();
  hkInt8 *indicesInOut = trackInOut.accessIndices();

    if (numDataInOut != 0 && !indicesMatch(numDataIn, numDataInOut, indicesIn, indicesInOut, capacity)) {
    const int numRealsInOut = numReals * numDataInOut;
    hkLocalBuffer<hkInt8> oldIndices(capacity);
    hkLocalBuffer<hkReal> oldData(numRealsInOut);
    hkLocalBuffer<hkReal> oldWeights(numDataInOut);

    FUN_1416550a0(oldIndices.begin(), indicesInOut, capacity);
    hkString::memCpy4(oldData.begin(), trackInOut.accessDataReal(), numRealsInOut);
    hkString::memCpy4(oldWeights.begin(), sparseTrackWeights, numDataInOut);

    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int oldIndex = oldIndices[i];
        if (oldIndex == -1) {
          hkString::memSet4(dataInOut, 0, numReals);
          sparseTrackWeights[i] = 0.0f;
          indicesInOut[i] = -1;
        } else {
          hkString::memCpy4(dataInOut, oldData.begin() + oldIndex * numReals, numReals);
          sparseTrackWeights[i] = oldWeights[oldIndex];
          indicesInOut[i] = (hkInt8)i;
        }
        dataInOut += numReals;
      }
    }
    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int index = indicesIn[i];
        if (index == -1) {
          dataInOut += numReals;
        } else {
          const hkReal *dataIn = trackIn.getDataReal() + index * numReals;
          if (overlay && indicesInOut[i] != -1) {
            hkString::memSet4(dataInOut, 0, numReals);
            sparseTrackWeights[i] = 0.0f;
          }
          for (int j = 0; j < numReals; j++) {
            *dataInOut += weight * *dataIn;
            dataInOut++;
            dataIn++;
          }
          sparseTrackWeights[i] += weight;
          indicesInOut[i] = (hkInt8)i;
        }
      }
    }
    trackInOut.setNumData((hkInt16)capacity);
  } else {
    hkReal *dataInOut = trackInOut.accessDataReal();
    const int numRealsTotal = numReals * numDataIn;
    const hkReal *dataIn = trackIn.getDataReal();
    if (overlay || numDataInOut == 0) {
      FUN_1416550a0(indicesInOut, indicesIn, capacity);
      hkString::memSet4(dataInOut, 0, numRealsTotal);
      hkString::memSet4(sparseTrackWeights, 0, numDataIn);
      trackInOut.setNumData((hkInt16)numDataIn);
    }
    for (int i = 0; i < numRealsTotal; i++)
      dataInOut[i] += weight * dataIn[i];
    for (int i = 0; i < numDataIn; i++)
      sparseTrackWeights[i] += weight;
  }
}
}   // namespace f4m_14188d1b0

// @f4 0x14188da10
namespace f4m_14188da10 {

// src: PC_PDB_2019 (class hkbGeneratorOutput; a private copy with its track types, the kit header is data-only)
class hkbGeneratorOutput
{
public:
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 0x10
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };

    struct Tracks;

    class ConstTrack
    {
    public:
        ConstTrack(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        int getNumData() const { return m_header->m_numData; }
        int getElementSizeBytes() const { return m_header->m_elementSizeBytes; }
        TrackTypes getType() const { return m_header->m_type; }
        const hkReal* getDataReal() const { return m_data; }
        const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        const hkInt8* getIndices() const { return reinterpret_cast<const hkInt8*>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15); }

        TrackHeader* m_header;
        hkReal* m_data;
    };

    class Track : public ConstTrack
    {
    public:
        Track(TrackHeader* header, hkReal* data) : ConstTrack(header, data) {}
        hkReal* accessDataReal() { return m_data; }
        hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        hkInt8* accessIndices() { return reinterpret_cast<hkInt8*>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15); }
        void setNumData(int numData) { m_header->m_numData = static_cast<hkInt16>(numData); }
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
private:
    static void blendInSparseTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkReal weight, hkbGeneratorOutput::Track trackInOut, hkReal* sparseTrackWeights, bool overlay);
};

// src: PC_PDB_2019 0x14188da10
void hkbGeneratorOutputUtils::blendInSparseTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkReal weight, hkbGeneratorOutput::Track trackInOut, hkReal* sparseTrackWeights, bool overlay)
{
    const int numDataIn = trackIn.getNumData();

    if ((numDataIn == 0) || (weight == 0.0f))
    {
        return;
    }

    const int numDataInOut = trackInOut.getNumData();

    if (numDataInOut == 0)
    {
        // An empty output can take the incoming indices directly.
        const hkReal* src = trackIn.getDataReal();
        hkReal* dst = trackInOut.accessDataReal();

        if (weight == 1.0f)
        {
            hkString::memCpy4(dst, src, (trackIn.getElementSizeBytes() * numDataIn) >> 2);
        }
        else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
        {
            const hkQsTransformf* srcTransforms = reinterpret_cast<const hkQsTransformf*>(src);
            hkQsTransformf* dstTransforms = reinterpret_cast<hkQsTransformf*>(dst);
            for (int i = 0; i < numDataIn; i++)
            {
                // Q14: Keep the SIMD weight local to the transform and the scalar product local to its loop.
                const hkSimdFloat32& amount = weight;
                dstTransforms[i].setZero();
                dstTransforms[i].blendAddMul(srcTransforms[i], amount);
            }
        }
        else
        {
            for (int i = 0; i < numDataIn; i++)
            {
                const hkReal scaled = weight * src[i];
                dst[i] = scaled;
            }
        }

        hkString::memCpy(trackInOut.accessIndices(), trackIn.getIndices(), numDataIn);
        trackInOut.setNumData(numDataIn);

        for (int i = 0; i < numDataIn; i++)
        {
            sparseTrackWeights[i] = weight;
        }
    }
    else
    {
        const int numFloatsPerElement = trackIn.getElementSizeBytes() >> 2;
        const int numTempFloats = numFloatsPerElement * numDataInOut;

        hkReal* tempData = hkAllocateStack<hkReal>(numTempFloats);
        hkInt8* tempIndices = hkAllocateStack<hkInt8>(numDataInOut);
        hkReal* tempWeights = hkAllocateStack<hkReal>(numDataInOut);

        // Snapshot the output before the sorted merge writes over it.
        {
            const hkReal* dataInOut = trackInOut.accessDataReal();
            const hkInt8* indicesInOut = trackInOut.accessIndices();
            hkString::memCpy4(tempData, dataInOut, numTempFloats);
            hkString::memCpy(tempIndices, indicesInOut, numDataInOut);
        }
        hkString::memCpy4(tempWeights, sparseTrackWeights, numDataInOut);

        hkInt16 inIndex = 0;
        bool inDone = false;
        hkInt16 tempIndex = 0;
        hkInt16 outIndex = 0;
        bool tempDone = false;

        hkReal* tempDataPtr = tempData;
        hkInt8* outIndices = trackInOut.accessIndices();
        const hkInt8* inIndices = trackIn.getIndices();
        const hkInt8* tempIndicesPtr = tempIndices;
        const hkReal* inData = trackIn.getDataReal();
        hkReal* outData = trackInOut.accessDataReal();

        enum { COPY_IN = 0, COPY_TEMP = 1, BLEND = 2 };

        while (true)
        {
            if (inDone && tempDone)
            {
                break;
            }

            int mode = BLEND;
            if (inDone)
            {
                mode = COPY_TEMP;
            }
            else if (tempDone)
            {
                mode = COPY_IN;
            }
            else if (*inIndices > *tempIndicesPtr)
            {
                mode = COPY_TEMP;
            }
            else if (*inIndices < *tempIndicesPtr)
            {
                mode = COPY_IN;
            }

            if (mode == COPY_IN)
            {
                if (weight == 1.0f)
                {
                    hkString::memCpy4(outData, inData, numFloatsPerElement);
                }
                else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
                {
                    hkQsTransformf* dst = reinterpret_cast<hkQsTransformf*>(outData);
                    dst->setZero();
                    const hkSimdFloat32& w = weight;
                    const hkQsTransformf& transform = *reinterpret_cast<const hkQsTransformf*>(inData);
                    dst->blendAddMul(transform, w);
                }
                else
                {
                    for (int i = 0; i < numFloatsPerElement; i++)
                    {
                        const hkReal delta = inData[i] * weight;
                        outData[i] += delta;
                    }
                }

                *outIndices = *inIndices;
                sparseTrackWeights[outIndex] = weight;

                inIndex++;
                inIndices++;
                inData += numFloatsPerElement;
                if (inIndex >= numDataIn)
                {
                    inDone = true;
                }
            }
            else
            {
                if (overlay && (mode == BLEND))
                {
                    hkString::memSet4(outData, 0, numFloatsPerElement);
                    sparseTrackWeights[outIndex] = 0.0f;
                }
                else
                {
                    hkString::memCpy4(outData, tempDataPtr, numFloatsPerElement);
                    sparseTrackWeights[outIndex] = tempWeights[tempIndex];
                }

                *outIndices = *tempIndicesPtr;

                tempIndex++;
                tempIndicesPtr++;
                tempDataPtr += numFloatsPerElement;
                if (tempIndex >= numDataInOut)
                {
                    tempDone = true;
                }

                if (mode == BLEND)
                {
                    if (overlay && (weight == 1.0f))
                    {
                        hkString::memCpy4(outData, inData, numFloatsPerElement);
                    }
                    else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
                    {
                        hkQsTransformf& dst = *reinterpret_cast<hkQsTransformf*>(outData);
                        const hkQsTransformf& other = *reinterpret_cast<const hkQsTransformf*>(inData);
                        hkVector4f w;
                        w.setAll(weight);

                        hkVector4f weightedTranslation;
                        weightedTranslation.setMul(w, other.m_translation);
                        dst.m_translation.add(weightedTranslation);
                        const hkVector4f scale = other.m_scale;
                        dst.m_scale.addMul(scale, w);

                        // Choose the quaternion sign that agrees with the accumulated rotation.
                        const hkVector4f previous = dst.m_rotation.m_vec;
                        const hkVector4fComparison flip = other.m_rotation.m_vec.dot<4>(previous).lessZero();
                        hkVector4f adjusted;
                        adjusted.setFlipSign(other.m_rotation.m_vec, flip);
                        dst.m_rotation.m_vec.setAddMul(dst.m_rotation.m_vec, adjusted, w);
                    }
                    else
                    {
                        for (int i = 0; i < numFloatsPerElement; i++)
                        {
                            outData[i] = weight * inData[i] + outData[i];
                        }
                    }

                    sparseTrackWeights[outIndex] += weight;

                    inIndex++;
                    inIndices++;
                    inData += numFloatsPerElement;
                    if (inIndex >= numDataIn)
                    {
                        inDone = true;
                    }
                }
            }

            outIndex++;
            outIndices++;
            outData += numFloatsPerElement;
        }

        trackInOut.setNumData(outIndex);

        hkDeallocateStack<hkReal>(tempWeights, numDataInOut);
        hkDeallocateStack<hkInt8>(tempIndices, numDataInOut);
        hkDeallocateStack<hkReal>(tempData, numTempFloats);
    }
}
}   // namespace f4m_14188da10
