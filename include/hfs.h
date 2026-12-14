#ifndef HFS_H
#define HFS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Definições para o disco

#define BLOCKS_SIZE 512
#define MAX_BLOCKS 2048

#define MAX_RECORDS 2048
#define MAX_FILENAME 32
#define MAX_EXTENTS 64 //OverFlow

#define ROOT_CNID 2 // identificador da pasta raiz do sistema

#define HFS_LABEL "HFS1"

// Tipos de node na tree 

typedef enum{
    HFS_DIRECTORY = 1,
    HFS_FILE = 2
} HFSNodeType;

typedef struct{

    char label[4];

    char volumeName[30];

    uint32_t totalBlocks;
    uint32_t blockSize;

    uint32_t totalRecords; // total de gravações no volume
    uint32_t nextCNID; // proximo identificador no volume

} HFSHeader; //será o cabeçalho do disco

typedef struct{
    uint8_t blocks[MAX_BLOCKS]; 
} HFSBitMap;

typedef struct{
    uint8_t data[BLOCKS_SIZE];
} HFSBlocks;

typedef struct{

    uint32_t starBlock;
    uint32_t countBlock;

} HFSExtent;

typedef struct {

    uint32_t size;
    uint32_t countExtent;
    HFSExtent extents[MAX_EXTENTS];

} HFSFork;

typedef struct{

    uint8_t active;

    uint32_t cnid;
    uint32_t parentCNID;

    uint8_t type;

    char name[MAX_FILENAME];

    HFSFork dataFork;
    HFSFork resourceFork;

} HFSDiskRecord;

typedef struct HFSRamRecord {

    uint32_t cnid;
    uint32_t parentCNID;

    HFSNodeType type;

    char name[MAX_FILENAME];

    HFSFork dataFork;
    HFSFork resourceFork;

    struct HFSRamRecord *next;

} HFSRamRecord;

typedef struct{

    FILE *disk;
    HFSHeader header;
    HFSBitMap bitmap;
    HFSRamRecord *catalog;
    HFSRamRecord *currentDirectory;

} HFSVolume;

int hfs_format(const char *path, const char *volumeName);

int hfs_open(HFSVolume *volume, const char *path);

int hfs_close(HFSVolume *volume);

void hfs_print_info(const HFSVolume *volume);

/* Funcoes de gerenciamento do catalogo */

int hfs_load_catalog(HFSVolume *volume);

int hfs_save_catalog(HFSVolume *volume);

#endif