#include "main/data/DataObject.hpp"
#include "main/data/FileLoader.hpp"

static int s_dataCount;

THUMB DataObject::DataObject()
{
    m_flag = 0;
    m_addr = 0;
}

THUMB DataObject::~DataObject()
{
}

THUMB void DataObject::setup(const char* filename, int a, int b)
{
    m_flag |= 1;
    m_addr = dss::g_File.allocAndLoad(filename, b, (dss::File::LoadSwitch)a);
    m_size = dss::g_File.getSize();
    s_dataCount++;
}

THUMB void DataObject::setup(void* addr)
{
    m_addr = addr;
    s_dataCount++;
}

THUMB void DataObject::cleanup()
{
    if (m_flag & 1) {
        freeAppHeap(&g_MainHeap, m_addr);
    }
    m_flag = 0;
    m_addr = 0;
    s_dataCount--;
}

THUMB void* DataObject::getAddr()
{
    return m_addr;
}

THUMB long DataObject::getSize()
{
    return m_size;
}

THUMB int DataObject::reload(const char* filename, int a)
{
    return dss::g_File.loadToBuffer(filename, m_addr, a);
}

THUMB void LZDataObject::setup(const char* filename, int a, int b)
{
    m_flag |= 1;
    m_addr = dss::g_File.allocAndLoad(filename, b, (dss::File::LoadSwitch)a);
    m_size = dss::g_File.getSize();
    if (isCompressed(m_addr)) {
        m_size = getUncompressedSize(m_addr);
        void* data = uncompressAlloc(m_addr);
        freeAppHeap(&g_MainHeap, m_addr);
        m_addr = data;
    }
    s_dataCount++;
}

THUMB void LZDataObject::setup(void* addr)
{
    s_dataCount++;
    m_addr = addr;
}

// DQ VI: uncompresses the data in place of the compressed one (which is kept)
THUMB void DataObject::uncompress()
{
    if (isCompressed(m_addr)) {
        m_flag = 0;
        m_flag |= 1;
        m_size = getUncompressedSize(m_addr);
        m_addr = uncompressAlloc(m_addr);
    }
}

inline void DataObject::loadCompressed(const char* filename, dss::File::LoadSwitch sw, int b)
{
    m_flag |= 1;
    m_addr = dss::g_File.loadCompressed(filename, sw, b);
    m_size = dss::g_File.getSize();
    s_dataCount++;
}

THUMB void FileDataObject::setup(const char* filename, int a, int b)
{
    loadCompressed(filename, (dss::File::LoadSwitch)a, b);
}
