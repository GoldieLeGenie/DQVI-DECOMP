#include "main/dss/Billboard.hpp"

THUMB void TextureBillboard::setupBillboard(const BillboardVertex* vertex, const BillboardTexCoord* texCoord, void* texture)
{
    texture_ = texture;
    ((TextureObject*)texture_)->loadToVram(1);
    setVertex(vertex);
    setTexCoord(texCoord);
    RenderObject::texture_ = texture_;
}

THUMB void TextureBillboard::releaseTexture()
{
    ((TextureObject*)texture_)->freeVram();
}

THUMB void TextureBillboard::changeTexture(int a)
{
    ((TextureObject*)texture_)->transferFrom((TextureObject*)(void*)a, 0);
}
