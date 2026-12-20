#include "main/profile/Profile.hpp"
#include "main/status/GameFlag.hpp"

#pragma thumb on

void profile::Profile::setup()
{
    pSYSTEM = profiledata_.system;
    pASSETS = profiledata_.assets;
    pPLAYER = profiledata_.player;
    pLOCATION = profiledata_.location;
    pPARTY = profiledata_.party;
    pMONSTER = profiledata_.monster;
    pDREAM = profiledata_.dream;
    dss::memset(&profiledata_, 0xd5, sizeof(profiledata_));
    dss::memset(profiledummy_, 0xc5, sizeof(profiledummy_));
}

bool profile::Profile::calcCheckSum()
{
    PROFILE_SYSTEM* pSYS = profiledata_.system;
    unsigned char* ptr;
    unsigned int keep = pSYS->CHECKSUM;
    unsigned int sum = 0;
    pSYS->CHECKSUM = 0;
    ptr = (unsigned char*)&profiledata_;
    for (int i = 0; i < (int)sizeof(profiledata_); i++) {
        sum += *ptr++;
    }
    pSYS->CHECKSUM = sum;
    if (sum == keep) {
        return true;
    }
    return false;
}

bool profile::Profile::isValidData()
{
    if (!ProfileUtility::isValidChunk(&profiledata_.systemChunk, "arte", sizeof(PROFILE_SYSTEM), 1)) {
        return false;
    }
    if (profiledata_.system[0].VER == 910151558) {
        return true;
    }
    return false;
}

void profile::ProfileUtility::nameCopy(unsigned char* dst, int size, unsigned char* src)
{
    dss::strcpy_s((char*)dst, size, (const char*)src);
}

void profile::ProfileUtility::collectFx32Vector3(FX32HOLDER* holder, dss::Fix32Vector3* vec)
{
    holder->vx = vec->vx.value;
    holder->vy = vec->vy.value;
    holder->vz = vec->vz.value;
}

void profile::ProfileUtility::deliverFx32Vector3(dss::Fix32Vector3* vec, FX32HOLDER* holder)
{
    vec->vx.value = holder->vx;
    vec->vy.value = holder->vy;
    vec->vz.value = holder->vz;
}

void profile::ProfileUtility::collectGameFlag(unsigned char* WRITE, status::GameFlag* flag)
{
    for (int i = 0; i < 128; i++) {
        int W = 0;
        for (int j = 0; j < 8; j++) {
            W <<= 1;
            W |= flag->check(i * 8 + j);
        }
        WRITE[i] = W;
    }
}

void profile::ProfileUtility::deliverGameFlag(status::GameFlag* flag, unsigned char* WRITE)
{
    for (int i = 0; i < 128; i++) {
        int W = WRITE[i];
        int F = 0x80;
        for (int j = 0; j < 8; j++) {
            if (W & F) {
                flag->set(i * 8 + j);
            } else {
                flag->remove(i * 8 + j);
            }
            F >>= 1;
        }
    }
}

bool profile::ProfileUtility::isValidProfile(PROFILE_RECORD* record)
{
    if (!isValidChunk(&record->systemChunk, "arte", sizeof(PROFILE_SYSTEM), 1)) {
        return false;
    }
    if (record->system[0].VER == 910151558) {
        return true;
    }
    return false;
}

void profile::ProfileUtility::setChunk(CHUNK_HEADER* chunk, const char* id, unsigned short size, unsigned short count)
{
    chunk->ID[0] = id[0];
    chunk->ID[1] = id[1];
    chunk->ID[2] = id[2];
    chunk->ID[3] = id[3];
    chunk->SIZE = size;
    chunk->COUNT = count;
}

bool profile::ProfileUtility::isValidChunk(CHUNK_HEADER* chunk, const char* id, unsigned short size, unsigned short count)
{
    if (chunk->ID[0] != id[0]) {
        return false;
    }
    if (chunk->ID[1] != id[1]) {
        return false;
    }
    if (chunk->ID[2] != id[2]) {
        return false;
    }
    if (chunk->ID[3] != id[3]) {
        return false;
    }
    if (chunk->SIZE != size) {
        return false;
    }
    if (chunk->COUNT != count) {
        return false;
    }
    return true;
}
