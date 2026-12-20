#pragma ipa file
#include "ov001/town/riseup/BillbordItemResource.hpp"

THUMB twn::BillbordItemResource::BillbordItemResource()
{
}

THUMB twn::BillbordItemResource::~BillbordItemResource()
{
}

THUMB void twn::BillbordItemResource::initialize()
{
    maxStorage_ = RESOURCE_ITEM_MAX;
    ResourceStorage::initialize();
}

THUMB void twn::BillbordItemResource::terminate()
{
    ResourceStorage::terminate();
}

THUMB BillboardItem* twn::BillbordItemResource::getResource(unsigned short id)
{
    return &m_item[ResourceStorage::getResource(id)];
}

THUMB int twn::BillbordItemResource::loadResource(int id)
{
    int area = getEmptyArea();
    if ((unsigned int)id < 0x102) {
        m_item[area].loadSheetIcon("data/RISE/item.tex", id);
    } else {
        switch (id) {
        case 1000:
            m_item[area].loadIconTexture("data/rise/gold.tex");
            break;
        case 1001:
            m_item[area].loadIconTexture("data/rise/exclamation.tex");
            break;
        case 1002:
            m_item[area].loadIconTexture("data/rise/question.tex");
            break;
        case 1003:
            m_item[area].loadIconTexture("data/rise/heart.tex");
            break;
        case 9999:
            m_item[area].loadIconTexture("data/rise/number.tex");
            break;
        }
    }
    return area;
}

THUMB void twn::BillbordItemResource::releaseResource(unsigned short id)
{
    m_item[getResourceArea(id)].cleanup();
}
