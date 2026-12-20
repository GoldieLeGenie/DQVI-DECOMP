#include "main/dss/ModelFile.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "nitro/os.hpp"

NNSG3dResTex* g_lastModelTexture;
int g_skipTextureLoad;

ARM ModelFile::ModelFile()
{
    modelFile_ = NULL;
    model_ = NULL;
}

ARM void ModelFile::setModelFile(void* data)
{
    bindModelFile(data);
}

ARM void ModelFile::release()
{
    releaseModelFile();
}

ARM void ModelFile::reloadTextures()
{
    releaseTextures();
    loadTextures();
}

ARM void ModelFile::bindModelFile(void* data)
{
    modelFile_ = data;
    if (g_skipTextureLoad != 0) {
        g_skipTextureLoad = 0;
    } else {
        loadTextures();
    }
    model_ = NNS_G3dGetMdlByIdx(func_02016ccc(modelFile_), 0);
    NNSG3dResMdlSet* mdlSet = func_02016ccc(modelFile_);
    for (int i = 0; i < mdlSet->dict.numEntry; i++) {
        model_ = NNS_G3dGetMdlByIdx(func_02016ccc(modelFile_), i);
        func_020141b0(0, 0, 2, 0, 0x1f, 0x8000);
        func_020169c0(model_, 0, 0x8000);
    }
}

ARM void ModelFile::releaseModelFile()
{
    releaseTextures();
}

ARM void ModelFile::loadTextures()
{
    NNSG3dResMdlSet* mdlSet = func_02016ccc(modelFile_);
    NNSG3dResTex* tex = func_02016cd4(modelFile_);
    if (tex == NULL) {
        return;
    }
    g_lastModelTexture = tex;
    texture_ = tex;
    int texSize = func_02013a0c(tex);
    func_02013a1c(tex);
    int plttSize = func_02013ae8(tex);
    int texKey = g_VramTransferManager.allocTexVram(texSize);
    int plttKey = g_VramTransferManager.allocPlttVram(plttSize);
    setPaletteEffectTexture(tex);
    if (!(tex->texInfo.flag & 1)) {
        func_02013a2c(tex, texKey, 0);
        func_02013af8(tex, plttKey);
        OS_Wait();
        func_02013a3c(tex, 1);
        func_02013afc(tex, 1);
    }
    func_02013f0c(mdlSet, tex);
}

ARM void ModelFile::releaseTextures()
{
    NNSG3dResMdlSet* mdlSet = func_02016ccc(modelFile_);
    NNSG3dResTex* tex = func_02016cd4(modelFile_);
    if (tex == NULL) {
        return;
    }
    func_02013f74(mdlSet);
    int plttKey = func_02013b2c(tex);
    int texKey;
    int tex4x4Key;
    func_02013ab8(tex, &texKey, &tex4x4Key);
    if (plttKey != 0) {
        g_VramTransferManager.freePlttVram(plttKey);
    }
    if (texKey != 0) {
        g_VramTransferManager.freeTexVram(texKey);
    }
    g_lastModelTexture = NULL;
    texture_ = NULL;
}

ARM void* ModelFile::getModelFile()
{
    return modelFile_;
}

ARM NNSG3dResMdl* ModelFile::getModel()
{
    return model_;
}

ARM NNSG3dResTex* getLastModelTexture()
{
    return g_lastModelTexture;
}

// DQ VI
ARM void clearLastModelTexture()
{
    g_lastModelTexture = NULL;
}
