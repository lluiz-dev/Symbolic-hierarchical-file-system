#include "../include/hfs.h"

/*
 * Calcula o inicio da regiao do catalogo.
 */
static long catalog_offset(void) {
    return sizeof(HFSHeader) + sizeof(HFSBitMap);
}

/*
 * Calcula o inicio da regiao dos blocos de dados.
 */
static long data_offset(void) {

    return catalog_offset() + (long)MAX_RECORDS * sizeof(HFSDiskRecord);
}

/*
 * Formata um novo volume HFS.
 */
int hfs_format(const char *path, const char *volumeName) {

    FILE *disk = fopen(path, "wb+");

    if (disk == NULL) {
        perror("Erro ao criar disco");
        return -1;
    }

    /* Inicializa o cabecalho */

    HFSHeader header = {0};

    memcpy(header.label, HFS_LABEL, 4);

    strncpy(header.volumeName, volumeName, sizeof(header.volumeName) - 1);

    header.totalBlocks = MAX_BLOCKS;
    header.blockSize = BLOCKS_SIZE;
    header.totalRecords = 1;
    header.nextCNID = ROOT_CNID + 1;

    /* Inicializa o bitmap */

    HFSBitMap bitmap = {0};

    /* Inicializa os registros do catalogo */

    HFSDiskRecord records[MAX_RECORDS] = {0};

    /* Cria o diretorio raiz */

    records[0].active = 1;
    records[0].cnid = ROOT_CNID;
    records[0].parentCNID = ROOT_CNID;
    records[0].type = HFS_DIRECTORY;

    strcpy(records[0].name, "/");

     // 4. Gravando o Header
    fseek(disk, 0, SEEK_SET);

    if (fwrite(&header, sizeof(HFSHeader), 1, disk) != 1) {
        perror("Erro ao gravar o header");
        fclose(disk);
        return 0;
    }

    // 5. Gravando o Bitmap
    fseek(disk, sizeof(HFSHeader), SEEK_SET);

    if (fwrite(&bitmap, sizeof(HFSBitMap), 1, disk) != 1) {
        perror("Erro ao gravar o bitmap");
        fclose(disk);
        return 0;
    }

    // 6. Gravando o Catálogo
    fseek(disk, catalog_offset(), SEEK_SET);

    if (fwrite(records, sizeof(HFSDiskRecord), MAX_RECORDS, disk) != MAX_RECORDS) {
        perror("Erro ao gravar o catálogo");
        fclose(disk);
        return 0;
    }

    // 7. Inicializando a Área de Dados
    unsigned char emptyBlock[BLOCKS_SIZE] = {0};

    fseek(disk, data_offset(), SEEK_SET);

    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (fwrite(emptyBlock, BLOCKS_SIZE, 1, disk) != 1) {
            perror("Erro ao inicializar bloco");
            fclose(disk);
            return 0;
        }
    }

    // 8. Finalizando
    if (fclose(disk) != 0) {
        perror("Erro ao fechar o volume");
        return 0;
    }

    return 1;
}