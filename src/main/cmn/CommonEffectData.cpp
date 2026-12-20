#pragma ipa file
#include "main/cmn/CommonEffectData.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/data/FileLoader.hpp"
#include "nnsys/fnd.hpp"

inline FileDataObject::FileDataObject()
{
}

inline FileDataObject::~FileDataObject()
{
}

THUMB cmn::CommonEffectData::CommonEffectData()
{
}

THUMB cmn::CommonEffectData::~CommonEffectData()
{
}

THUMB void cmn::CommonEffectData::setup(int index)
{
    char path[0x80];
    char palette[0x80];
    if (index < 10000) {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03d.lz", index);
        dss::sprintf_s(palette, 0x80, "data/pam/effect%03d.pam", index);
    } else {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03db.lz", index - 10000);
        dss::sprintf_s(palette, 0x80, "data/pam/effect%03db.pam", index - 10000);
    }
    textureCounter_ = 0;
    effectData_.setup(path, 1, 1);
    if (dss::g_File.isExist(palette, dss::File::Switching)) {
        paletteData_.setup(palette, 0, 0);
    }
    m_effect_type = *(int*)getArchiveFile(effectData_.getAddr(), 0);
    if (m_effect_type == 0) {
        setupTexture();
    }
}

THUMB void cmn::CommonEffectData::setupTexture()
{
    TextureObject* texture = (TextureObject*)getArchiveFile(effectData_.getAddr(), 4);
    texture->loadToVram(0);
    dss::memcpy(&texture_, texture, sizeof(TextureObject));
    textureCounter_ = 2;
}

THUMB void cmn::CommonEffectData::trimTextureData()
{
    if (textureCounter_ != 0) {
        textureCounter_--;
        if (textureCounter_ == 0) {
            int size = getArchiveFileSize(effectData_.getAddr(), 4);
            void** heap = getAppHeap(&g_MainHeap);
            func_02092750(*heap, effectData_.getAddr(), effectData_.getSize() - size);
        }
    }
}

THUMB void cmn::CommonEffectData::cleanup()
{
    if (isEnable()) {
        if (m_effect_type == 0) {
            cleanupTexture();
        }
        effectData_.cleanup();
        paletteData_.cleanup();
        textureCounter_ = 0;
    }
}

THUMB void cmn::CommonEffectData::cleanupTexture()
{
    texture_.freeVram();
}

THUMB TextureObject* cmn::CommonEffectData::getTextureData()
{
    return &texture_;
}

THUMB void* cmn::CommonEffectData::getAnimationData(int index)
{
    return getArchiveFile(effectData_.getAddr(), index + 1);
}

THUMB void* cmn::CommonEffectData::getPaletteAnimData()
{
    if (!isPamEnable()) {
        return 0;
    }
    return paletteData_.getAddr();
}

THUMB int cmn::CommonEffectData::getAnimationCount()
{
    int count = 1;
    if (getArchiveFileSize(effectData_.getAddr(), 2) != 0) {
        count++;
        if (getArchiveFileSize(effectData_.getAddr(), 3) != 0) {
            count++;
        }
    }
    return count;
}

THUMB int cmn::CommonEffectData::isPamEnable()
{
    return paletteData_.getAddr() != 0;
}

THUMB void* cmn::CommonEffectData::getModelData()
{
    return getArchiveFile(effectData_.getAddr(), 1);
}

THUMB void* cmn::CommonEffectData::getAnimData(int index)
{
    if (getArchiveFileCount(effectData_.getAddr()) > index + 2) {
        return getArchiveFile(effectData_.getAddr(), index + 2);
    }
    return 0;
}

THUMB int cmn::CommonEffectData::isEnable()
{
    return effectData_.getAddr() != 0;
}

THUMB int cmn::CommonEffectData::getEffectType()
{
    return m_effect_type;
}

THUMB int cmn::CommonEffectData::isSecondEffect(int index)
{
    char path[0x80];
    dss::sprintf_s(path, 0x80, "data/effect/effect%03db.lz", index);
    return dss::g_File.isExist(path, dss::File::Switching);
}

// DQ VI: uncompressed size of an effect file, from its LZ header
THUMB int cmn::CommonEffectData::getEffectSize(int index)
{
    char path[0x80];
    char header[4];
    if (index < 10000) {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03d.lz", index);
    } else {
        dss::sprintf_s(path, 0x80, "data/effect/effect%03db.lz", index - 10000);
    }
    dss::g_File.readSize_ = 4;
    dss::g_File.readOffset_ = 0;
    dss::g_File.loadToBuffer(path, header, 1);
    return getUncompressedSize(header);
}
